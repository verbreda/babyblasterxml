# babyblasterxml

[![CI](https://github.com/verbreda/babyblasterxml/actions/workflows/ci.yml/badge.svg)](https://github.com/verbreda/babyblasterxml/actions/workflows/ci.yml)

`babyblasterxml` builds raw Ethernet test packets from XML definitions and
prints the resulting frame as a hex dump. It is intended for packet-generation
and protocol work on embedded Linux systems where a full GUI capture tool is
not practical.

Full documentation is available in the [GitHub Wiki](https://github.com/verbreda/babyblasterxml/wiki).

## Features

- XML packet definitions with bit-level field placement.
- Field types for signed/unsigned integers, MAC addresses, IPv4 addresses,
  IPv6 addresses, and hex byte arrays.
- Automatic IPv4 total length, IPv4 header checksum, UDP length, and IPv4 UDP
  checksum calculation.
- Strict validation of packet size, field width, addresses, and numeric values.
- Packet buffer limited to `ETH_MAX_PKT_LEN_B` (2000 bytes); oversized or
  malformed configurations are rejected instead of overflowing memory.
- `pcap_iface_mgr` is vendored as a git submodule and linked for interface
  discovery, capture, raw-frame transmit, and packet statistics.

## Requirements

- Linux
- CMake 3.16 or newer
- A C++20 compiler (`g++`)
- `libpcap` development files (`libpcap-dev`)

Raw capture and frame injection require `CAP_NET_RAW`/`CAP_NET_ADMIN` or root
privileges.

## Building from source

Clone with the submodule:

```bash
git clone --recurse-submodules <repository-url>
```

Or initialize the submodule in an existing checkout:

```bash
git submodule update --init --recursive
```

Configure and build:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
```

The executable is `build/babyblasterxml`.

## Usage

```bash
./build/babyblasterxml eth0 examples/tx_udp.xml --duration 5
./build/babyblasterxml eth0 examples/tx_udp.xml --count 100
./build/babyblasterxml eth0 examples/tx_udp.xml --period 1000 --threads 4
./build/babyblasterxml --list-interfaces
./build/babyblasterxml --help
```

`--list-interfaces` calls `pcap_iface_mgr::discover_interfaces()` directly and
prints the interface name, MAC address, and IPv4 address when available.

Transmission is assumed for all invocations other than `--list-interfaces` and
`--help`: `babyblasterxml <interface> <tx_config>` builds the frame from the XML
configuration and injects it on `<interface>` through
`pcap_iface_mgr::InterfaceManager`. The run parameters `duration` (seconds),
`count` (generated frames), `period` (microseconds), and `threads` (workers) can
be set as attributes on `<transmit>` or with the matching `--duration`,
`--count`, `--period`, and `--threads` command-line options. A command-line
option overrides the corresponding XML attribute (including explicit `0` for
`duration` and `count`); when omitted from both, defaults are `duration=0` (until
interrupted), `count=0` (unlimited), `period=1000000`, and `threads=1`.
`SIGINT`/`SIGTERM` also stop transmission cleanly. Raw frame injection requires
`CAP_NET_RAW`/`CAP_NET_ADMIN` or root privileges.

`--help` prints a short summary. The complete documentation is provided by the
installed man page:

```bash
man babyblasterxml
```

The command loads the transmit configuration, builds the complete Ethernet
frame, and prints its metadata and hex contents. Invalid XML, malformed field
values, unsupported field types, odd bit lengths, and packets larger than the
internal buffer are reported as errors with a non-zero exit status.

### Packet configuration

A transmit configuration contains one `<transmit>` element and one or more
`<field>` elements. The `<transmit>` element must be the only root element;
any XML parse error or malformed field is reported and causes a non-zero exit:

```xml
<transmit name="tx_udp" period="1000000" threads="1">
    <field name="eth.dst-mac" type="mac-address" lengthBytes="6"
           value="01-00-5E-00-00-01" />
    <field name="eth.src-mac" type="mac-address" lengthBytes="6"
           value="00-00-00-00-00-00" />
    <field name="eth.typelen" type="unsigned" format="hex"
           lengthBytes="2" value="0x0800" />

    <field name="ipv4.version" type="unsigned" lengthBits="4" value="4" />
    <field name="ipv4.ihl" type="unsigned" lengthBits="4" value="5" />
    <field name="ipv4.dscp" type="unsigned" lengthBits="6" value="0" />
    <field name="ipv4.ecn" type="unsigned" lengthBits="2" value="0" />
    <field name="ipv4.total-length" type="unsigned" lengthBits="16" />
    <field name="ipv4.identification" type="unsigned"
           lengthBits="16" value="1" />
    <field name="ipv4.flags" type="unsigned" lengthBits="3" value="0" />
    <field name="ipv4.fragment-offset" type="unsigned"
           lengthBits="13" value="0" />
    <field name="ipv4.ttl" type="unsigned" lengthBits="8" value="64" />
    <field name="ipv4.protocol" type="unsigned" lengthBits="8" value="17" />
    <field name="ipv4.header-checksum" type="unsigned" lengthBits="16" />
    <field name="ipv4.src-address" type="ipv4-address"
           lengthBytes="4" value="192.168.1.1" />
    <field name="ipv4.dst-address" type="ipv4-address"
           lengthBytes="4" value="239.0.0.1" />

    <field name="udp.src-port" type="unsigned" lengthBytes="2" value="1234" />
    <field name="udp.dst-port" type="unsigned" lengthBytes="2" value="1234" />
    <field name="udp.length" type="unsigned" lengthBytes="2" />
    <field name="udp.checksum" type="unsigned" lengthBytes="2" />
    <field name="udp.payload" type="bytearray" format="hex">
        00 01 02 03 04 05 06 07 08 09 0A 0B 0C 0D 0E 0F
    </field>
</transmit>
```

Field lengths may be specified with `lengthBits` or `lengthBytes`. Byte arrays
may also derive their length from the value. A hex byte-array value may be
written with or without a leading `0x`/`0X` prefix (`0x0011` and `00 11` are
equivalent); non-hex characters are ignored, so spaces, colons, and dashes are
accepted as separators. The prefix must introduce an even number of hex digits,
so `0x` alone or `0xA` is rejected. Optional `<transmit>` attributes
control pacing and stopping: `duration` is the run duration in seconds (`0` =
until interrupted), `count` is the maximum number of frames to generate (`0` =
unlimited), `period` is the transmit pacing interval in microseconds (`> 0`),
and `threads` is the number of transmit workers (`1` to `32`). All four are
validated when the configuration is loaded.

The fields `ipv4.total-length`, `ipv4.header-checksum`, `udp.length`, and
`udp.checksum` are computed automatically when their `value` is omitted. The
IPv4 header checksum uses the configured `ipv4.ihl`, so IPv4 options are
supported. The UDP checksum is generated over the IPv4 pseudo-header plus the
UDP datagram (IPv6 is not supported); when a `value` is present it is used
as-is (except `ipv4.header-checksum`, which is always computed when that field
is present). Protocol-role field names such as `ipv4.version` and
`ipv4.total-length` may appear only once per configuration, and an
`ipv4.version` field is required whenever IPv4 total length, IPv4 header
checksum, or UDP checksum is computed.

Derived fields are driven by declarative section/offset tables in
`src/pkt_transmit_cfg.cpp` (`kSections`, `kFieldDescriptors`, and `kRoleNames`).
The legacy `ipv4.*`/`udp.*` names resolve to section/role pairs through those
tables; alternatively, a field can assign its role explicitly:

```xml
<field name="v"   section="ipv4" role="version"      type="unsigned" lengthBits="4" value="4"/>
<field name="len" section="ipv4" role="total-length" type="unsigned" lengthBits="16"/>
```

Each section's anchor field (`version` for `ipv4`, `header` for `udp`) supplies
the offset used to compute its length and checksum spans; adding another
protocol section means adding one table entry rather than new name checks.

IPv6 fields use `type="ipv6-address"` with `lengthBytes="16"`. Integer fields
support 1 to 32 bits; MAC addresses require 48 bits, IPv4 addresses require 32
bits, and IPv6 addresses require 128 bits.

The bundled examples include:

- `tx_udp.xml` — VLAN-tagged IPv4/UDP frame.
- `tx_arp_req.xml` — broadcast ARP request for `192.168.1.1`, padded to the
  60-byte Ethernet minimum.
- `tx_arp_grat.xml` — gratuitous ARP announcement (request opcode) for
  `192.168.1.10`.
- `tx_icmp_echo_req.xml` — IPv4 ICMP echo request with a 32-byte payload. Its
  ICMP checksum is precomputed for the included payload; update it if you
  change the ICMP fields.
- `tx_eth_raw.xml` — raw IEEE 802.3-style L2 frame whose two-byte length field
  is `46` and whose payload contains 46 sequential bytes.

## Interface and packet I/O

Interface handling and raw packet I/O are owned by the vendored
`third_party/pcap_iface_mgr` submodule. The legacy `PortPCAP` and `PortList`
wrappers were removed so packet setup does not duplicate interface discovery,
pcap filtering, or transmit handling. `--list-interfaces` calls
`discover_interfaces()` directly, while the default transmit invocation uses
`InterfaceManager` and `InterfaceSession` directly. This application only
transmits; capture is not exposed on the command line.

## Testing

The project builds a regression suite with CTest covering every field type,
derived lengths/checksums, malformed XML, automatic-field validation, CLI error
handling, and packet capacity boundaries:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug -DBUILD_TESTING=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

### Fuzzing

A libFuzzer harness (`tests/fuzz_packet_builder.cpp`) treats its input as an
XML transmit configuration, parses it, and builds the frame. Accepted inputs
exercise the field-placement, derived-length/checksum, and packet-byte-writing
paths; rejected inputs exercise the validation and error paths. Building the
harness requires Clang:

```bash
CC=clang CXX=clang++ cmake -S . -B build/fuzz -DCMAKE_BUILD_TYPE=Debug \
    -DBABYBLARTHOR_BUILD_FUZZERS=ON
cmake --build build/fuzz --target fuzz_packet_builder --parallel
mkdir -p artifacts
build/fuzz/fuzz_packet_builder tests/fuzz_corpus \
    -artifact_prefix=artifacts/ -max_len=8192
```

`tests/fuzz_corpus/` holds the bundled example configurations as seed inputs.
The harness bounds each input to 64 KiB and discards the builder's diagnostics
so only the fuzzer's own output is shown. A standalone (non-libFuzzer) driver
is available for smoke testing by compiling the file with
`-DBABYBL_FUZZ_STANDALONE`; it runs each file named on the command line, or
standard input once.

## Continuous integration and releases

GitHub Actions workflows in `.github/workflows` provide:

- Debug and Release builds with CTest on pushes and pull requests;
- AddressSanitizer/UBSan and ThreadSanitizer builds with CTest (mirrored as a
  sanitizer matrix job in `.gitlab-ci.yml`);
- a libFuzzer job that builds the packet-builder harness and runs it over the
  seed corpus (mirrored as an `allow_failure` job in `.gitlab-ci.yml`);
- a cppcheck static-analysis job;
- tagged release publishing.

To publish a release, create and push a `v*` tag:

```bash
git tag v0.1.0
git push github v0.1.0
```

The release workflow builds and tests the project, creates the Debian package,
generates `SHA256SUMS`, uploads the artifacts, and creates a GitHub Release.
The tag version is passed to CMake so package filenames match the tag (for
example `v1.2.3` produces `babyblasterxml-1.2.3-Linux.deb`).

A manual dry run can be started from the Actions tab with a release tag and
`publish` disabled; the workflow builds and uploads artifacts without creating
a GitHub Release.

## Installing

From a `.deb` package (see below), `scripts/postinst` automatically applies the
`cap_net_raw` and `cap_net_admin` capabilities to `/usr/sbin/babyblasterxml`.
A manual `cmake --install` does **not** set capabilities so that staged installs
work without root; apply them explicitly if needed:

```bash
sudo cmake --install build --config Release
sudo cmake --build build --target setcap
```

The install provides:

- `/usr/sbin/babyblasterxml`
- `/usr/lib/cmake/babyblasterxml/babyblasterxmlConfig.cmake` and exported
  `babyblasterxml::babyblasterxml` target metadata
- `/usr/share/man/man1/babyblasterxml.1`
- `/usr/share/babyblasterxml/examples/*.xml`

The example configurations can be used directly with the installed binary:

```bash
babyblasterxml eth0 /usr/share/babyblasterxml/examples/tx_udp.xml --count 100
```

## Debian package workflow

To build, inspect, and install a `.deb` locally (replace `1.2.3` with the
desired version):

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release \
    -DBABYBLARTHOR_VERSION=1.2.3 -DBUILD_TESTING=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
cmake --build build --target package
dpkg-deb -I build/babyblasterxml-1.2.3-Linux.deb
dpkg-deb -c build/babyblasterxml-1.2.3-Linux.deb
sudo dpkg -i build/babyblasterxml-1.2.3-Linux.deb
```

The package is named `babyblasterxml-<version>-Linux.deb`, declares its
maintainer, homepage, section, priority, dependencies, and description, and
runs `scripts/postinst` once on installation to apply raw-socket capabilities.
Remove it with `sudo dpkg -r babyblasterxml`. Tagging a commit as `v1.2.3`
triggers `.github/workflows/release.yml`, which runs the same build/test/package
steps and publishes the `.deb`, executable, and `SHA256SUMS` on GitHub.

## License

This project is licensed under the MIT License. See `LICENSE`.
