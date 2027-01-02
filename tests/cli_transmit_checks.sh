#!/bin/bash
# Runs cli_transmit_checks.py inside a private network namespace with CAP_NET_RAW
# over that namespace's loopback interface. Exits 77 (CTest skip) when user
# namespaces or python3 are unavailable.
set -euo pipefail

if ! command -v python3 >/dev/null 2>&1; then
    exit 77
fi

script_dir=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)

if [ "$(id -u)" -eq 0 ]; then
    unshare_args=(-rn)
    if ! unshare "${unshare_args[@]}" true 2>/dev/null; then
        exit 77
    fi
else
    unshare_args=(-Urn)
    if ! unshare "${unshare_args[@]}" true 2>/dev/null; then
        exit 77
    fi
fi

exec unshare "${unshare_args[@]}" \
    python3 "$script_dir/cli_transmit_checks.py" "$1"
