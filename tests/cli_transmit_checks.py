#!/usr/bin/env python3
"""End-to-end transmit checks for XML transmit parameters and CLI overrides.

Run inside an isolated network namespace with loopback brought up (see
cli_transmit_checks.sh) so raw frame injection requires no host privileges or
external interfaces and touches no host traffic.
"""

import fcntl
import socket
import struct
import subprocess
import sys
import tempfile
import threading
import time
from pathlib import Path

SIOCGIFFLAGS = 0x8913
SIOCSIFFLAGS = 0x8914
IFF_UP = 0x1
ETH_P_ALL = 0x0003


def bring_loopback_up():
    sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    try:
        ifreq = struct.pack("16sH14x", b"lo", 0)
        flags = struct.unpack(
            "16sH14x", fcntl.ioctl(sock.fileno(), SIOCGIFFLAGS, ifreq)
        )[1]
        fcntl.ioctl(
            sock.fileno(),
            SIOCSIFFLAGS,
            struct.pack("16sH14x", b"lo", flags | IFF_UP),
        )
    finally:
        sock.close()


def run_case(bin_path, tmpdir, name, xml_attrs, cli_args, timeout):
    cfg_path = Path(tmpdir) / f"{name}.xml"
    cfg_path.write_text(
        f'<transmit {xml_attrs}>\n'
        '  <field name="eth.dst-mac" type="mac-address" lengthBytes="6" '
        '         value="ff:ff:ff:ff:ff:ff"/>\n'
        '  <field name="eth.src-mac" type="mac-address" lengthBytes="6" '
        '         value="02:00:00:00:00:01"/>\n'
        '  <field name="eth.type" type="unsigned" lengthBytes="2" '
        '         value="0x0806"/>\n'
        '  <field name="payload" type="bytearray" value="'
        + "00" * 40
        + '"/>\n'
        "</transmit>\n"
    )

    capture = socket.socket(
        socket.AF_PACKET, socket.SOCK_RAW, socket.htons(ETH_P_ALL)
    )
    capture.setsockopt(socket.SOL_SOCKET, socket.SO_RCVBUF, 4 * 1024 * 1024)
    capture.bind(("lo", 0))
    capture.settimeout(0.1)

    outgoing = [0]
    stop = threading.Event()

    def reader():
        while not stop.is_set():
            try:
                _, addr = capture.recvfrom(65535)
            except socket.timeout:
                continue
            except OSError:
                break
            # Loopback delivers each injected frame twice to AF_PACKET: once
            # as PACKET_OUTGOING and once looped back to the host. Count only
            # outgoing frames so one transmitted frame counts once.
            if addr[2] == socket.PACKET_OUTGOING:
                outgoing[0] += 1

    thread = threading.Thread(target=reader)
    thread.start()
    time.sleep(0.1)

    start = time.monotonic()
    try:
        proc = subprocess.run(
            [bin_path, "lo", str(cfg_path)] + cli_args,
            capture_output=True,
            text=True,
            timeout=timeout,
        )
    except subprocess.TimeoutExpired:
        stop.set()
        thread.join(timeout=2)
        capture.close()
        raise AssertionError(
            f"{name}: timed out after {timeout}s "
            f"(cli_args={cli_args}, outgoing={outgoing[0]})"
        )
    elapsed = time.monotonic() - start

    time.sleep(0.2)
    stop.set()
    thread.join(timeout=2)
    capture.close()

    if proc.returncode != 0:
        raise AssertionError(
            f"{name}: exit code {proc.returncode}\n"
            f"stdout:\n{proc.stdout}\nstderr:\n{proc.stderr}"
        )
    return proc.stdout, elapsed, outgoing[0]


def expect(condition, message):
    if not condition:
        raise AssertionError(message)


def main():
    bin_path = sys.argv[1]
    bring_loopback_up()

    with tempfile.TemporaryDirectory() as tmpdir:
        # 1. Attributes drive the run when no CLI options are given.
        stdout, elapsed, frames = run_case(
            bin_path,
            tmpdir,
            "xml_attributes",
            'name="t1" duration="30" count="5" period="10000" threads="2"',
            [],
            timeout=15,
        )
        expect("with 2 worker(s)" in stdout, f"threads attr ignored: {stdout}")
        expect(frames == 5, f"count attr expected 5 frames, got {frames}")
        expect(elapsed < 10, f"count attr did not stop promptly: {elapsed:.2f}s")

        # 2. CLI arguments override all four XML attributes, including
        # period (microseconds) and thread count.
        stdout, elapsed, frames = run_case(
            bin_path,
            tmpdir,
            "cli_overrides_all",
            'name="t2" duration="60" count="1000" period="2000000" '
            "threads=\"1\"",
            ["--duration", "30", "--count", "12",
             "--period", "5000", "--threads", "3"],
            timeout=15,
        )
        expect("with 3 worker(s)" in stdout, f"--threads ignored: {stdout}")
        expect(frames == 12, f"--count override expected 12 frames, got {frames}")
        expect(
            elapsed < 10,
            f"--period override ignored or slow: {elapsed:.2f}s",
        )

        # 3. Explicit --count 0 overrides a non-zero XML count, and --duration
        # overrides XML duration (stops at ~1s instead of 60s or 3 frames).
        _, elapsed, frames = run_case(
            bin_path,
            tmpdir,
            "cli_zero_overrides",
            'name="t3" duration="60" count="3" period="10000" threads="1"',
            ["--count", "0", "--duration", "1"],
            timeout=15,
        )
        expect(
            frames > 3,
            f"--count 0 did not override XML count=3: got {frames} frames",
        )
        expect(
            0.8 <= elapsed < 10,
            f"--duration 1 override unexpected runtime: {elapsed:.2f}s",
        )

        # 4. XML duration applies on its own when --duration is omitted.
        _, elapsed, frames = run_case(
            bin_path,
            tmpdir,
            "xml_duration",
            'name="t4" duration="1" count="0" period="20000" threads="1"',
            [],
            timeout=15,
        )
        expect(frames > 0, "XML duration run produced no frames")
        expect(
            0.8 <= elapsed < 10,
            f"XML duration=1 unexpected runtime: {elapsed:.2f}s",
        )

    print("CLI transmit parameter and override checks passed")


if __name__ == "__main__":
    main()
