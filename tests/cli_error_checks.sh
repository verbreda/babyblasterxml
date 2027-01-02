#!/bin/bash
set -euo pipefail

bin="$1"
example="$2"
iface="babyblasterxml-no-such-interface"

expect_failure() {
    if "$bin" "$@" >/dev/null 2>&1; then
        echo "Expected failure for: $*" >&2
        exit 1
    fi
}

expect_stderr() {
    expected="$1"
    shift
    if output=$("$bin" "$@" 2>&1 >/dev/null); then
        echo "Expected failure for: $*" >&2
        exit 1
    fi
    case "$output" in
        *"$expected"*) ;;
        *)
            echo "Expected '$expected' on stderr for: $*, got: $output" >&2
            exit 1
            ;;
    esac
}

expect_failure
expect_failure --bogus
expect_failure --transmit
expect_failure "$example"
expect_failure "$iface" "$example" --count 1
expect_failure "$iface" "$example" --duration notanumber
expect_failure "$iface" "$example" --unknown 1
expect_failure "$iface" "$example" --count
expect_failure "$iface" /nonexistent/babyblasterxml_config.xml

expect_failure "$iface" "$example" --period
expect_failure "$iface" "$example" --threads
expect_failure "$iface" "$example" --duration
expect_failure "$iface" "$example" --duration -1
expect_failure "$iface" "$example" --count -1
expect_stderr "ERROR: invalid value for --period" \
    "$iface" "$example" --period 0
expect_stderr "ERROR: invalid value for --period" \
    "$iface" "$example" --period -1
expect_stderr "ERROR: invalid value for --period" \
    "$iface" "$example" --period notanumber
expect_stderr "ERROR: invalid value for --period" \
    "$iface" "$example" --period 4294967296
expect_stderr "ERROR: invalid value for --threads" \
    "$iface" "$example" --threads 0
expect_stderr "ERROR: invalid value for --threads" \
    "$iface" "$example" --threads 33
expect_stderr "ERROR: invalid value for --threads" \
    "$iface" "$example" --threads -1
expect_stderr "ERROR: invalid value for --threads" \
    "$iface" "$example" --threads notanumber
expect_stderr "ERROR: unknown option --bogus" \
    "$iface" "$example" --bogus 10

# Valid CLI options (including explicit zeros) must pass argument parsing and
# config loading before failing on the nonexistent interface.
expect_stderr "ERROR: unknown interface" \
    "$iface" "$example" --duration 0 --count 0 --period 1000 --threads 4
expect_stderr "ERROR: unknown interface" \
    "$iface" "$example" --duration 5 --count 10 --period 2000 --threads 2

help_output=$("$bin" --help)
for opt in --duration --count --period --threads; do
    case "$help_output" in
        *"$opt"*) ;;
        *)
            echo "--help output does not mention $opt" >&2
            exit 1
            ;;
    esac
done

tmpdir=$(mktemp -d)
trap 'rm -rf "$tmpdir"' EXIT

make_config() {
    printf '<transmit %s>\n<field name="a" type="bytearray" value="00"/>\n</transmit>\n' \
        "$2" > "$1"
}

make_config "$tmpdir/all_attrs.xml" \
    'name="all" duration="3" count="25" period="5000" threads="2"'
expect_stderr "ERROR: unknown interface" "$iface" "$tmpdir/all_attrs.xml"
expect_stderr "ERROR: unknown interface" \
    "$iface" "$tmpdir/all_attrs.xml" \
    --duration 0 --count 0 --period 100 --threads 1

for bad in -1 abc "" 10s 18446744073709551616; do
    make_config "$tmpdir/bad_duration.xml" "name=\"bad\" duration=\"$bad\""
    expect_stderr "invalid duration" "$iface" "$tmpdir/bad_duration.xml"

    make_config "$tmpdir/bad_count.xml" "name=\"bad\" count=\"$bad\""
    expect_stderr "invalid count" "$iface" "$tmpdir/bad_count.xml"
done
