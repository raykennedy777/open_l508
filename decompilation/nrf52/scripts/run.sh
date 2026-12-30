#!/bin/bash
set -eu
cd "$(dirname "$0")/../../.."
out="$PWD/decompilation/nrf52"
projects="$(mktemp -d)"
trap 'rmdir "$projects" 2>/dev/null || true' EXIT
"${GHIDRA_HOME:?Set GHIDRA_HOME to Ghidra 12.x}/support/analyzeHeadless" "$projects" L508 -deleteProject \
 -import "$PWD/stock_firmware/nrf52/L508_NRF52832_S313_APP.bin" -processor ARM:LE:32:Cortex \
 -loader BinaryLoader -loader-baseAddr 0x26000 -scriptPath "$out/scripts" \
 -preScript SeedL508.java "$out/scripts/seeds.txt" -postScript ExportL508.java "$out"
