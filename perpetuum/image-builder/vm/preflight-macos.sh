#!/bin/bash
set -eu
[ "$(uname -s)" = Darwin ] || { echo "macOS required"; exit 2; }
printf 'Architecture: '; uname -m
printf 'Hardware: '; sysctl -n hw.model
printf 'Memory bytes: '; sysctl -n hw.memsize
printf 'Hypervisor support: '; sysctl -n kern.hv_support || true
df -h "$HOME"
for tool in brew qemu-img qemu-system-x86_64; do
  command -v "$tool" || printf '%s: missing\n' "$tool"
done
if [ -d /Applications/UTM.app ]; then echo "UTM: installed"; fi
free_kib=$(df -Pk "$HOME" | awk 'NR==2 {print $4}')
if [ "$free_kib" -lt 41943040 ]; then
  echo "Storage gate: less than 40 GiB available; defer persistent installation."
  exit 3
fi
echo "Storage gate: preliminary pass; monitor actual disk growth."
