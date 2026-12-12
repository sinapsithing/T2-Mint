#!/bin/bash
set -euo pipefail
umask 077
VM="$HOME/PERPETUUM/vm"
DISK="$VM/perpetuum.qcow2"
ISO="${DIOE_ISO:-$HOME/Downloads/linuxmint-22.3-mate-64bit.iso}"
fail() { echo "$*" >&2; exit 2; }
[ "$(uname -s)" = Darwin ] && [ "$(uname -m)" = x86_64 ] || fail "Intel macOS required"
case "${1:-status}" in
 status)
   df -h "$HOME"
   if [ -f "$DISK" ]; then qemu-img info "$DISK"; du -h "$DISK"; fi
   ;;
 init)
   command -v qemu-img >/dev/null || fail "Install QEMU first"
   mkdir -p "$VM"
   [ ! -e "$DISK" ] && [ ! -L "$DISK" ] || fail "Disk already exists"
   mkdir "$VM/.init-lock" || fail "Initialization locked"
   trap 'rmdir "$VM/.init-lock"' EXIT
   [ ! -e "$DISK" ] && [ ! -L "$DISK" ] || fail "Disk already exists"
   qemu-img create -f qcow2 "$DISK" 120G
   ;;
 live)
   command -v qemu-system-x86_64 >/dev/null || fail "Install QEMU first"
   [ "$(sysctl -n kern.hv_support)" = 1 ] || fail "HVF unavailable"
   [ -f "$ISO" ] || fail "ISO not found: $ISO"
   [ -n "${DIOE_ISO_SHA256:-}" ] || fail "Set trusted DIOE_ISO_SHA256 first"
   actual=$(shasum -a 256 "$ISO" | awk '{print $1}')
   [ "$actual" = "$DIOE_ISO_SHA256" ] || fail "ISO checksum mismatch"
   exec qemu-system-x86_64 -machine q35,accel=hvf -cpu host \
     -m 6144 -smp 4 -cdrom "$ISO" -boot d \
     -nic none -vga std -display cocoa -no-reboot
   ;;
 install|start)
   command -v qemu-system-x86_64 >/dev/null || fail "Install QEMU first"
   command -v qemu-img >/dev/null || fail "Install QEMU first"
   [ "$(sysctl -n kern.hv_support)" = 1 ] || fail "HVF unavailable"
   [ -f "$DISK" ] && [ ! -L "$DISK" ] || fail "Initialize a regular QCOW2 disk first"
   free_kib=$(df -Pk "$VM" | awk 'NR==2 {print $4}')
   [ "$free_kib" -ge 41943040 ] || fail "Storage gate: requires 40 GiB free"
   mkdir "$VM/.run-lock" || fail "VM already locked; inspect before manual recovery"
   trap 'rmdir "$VM/.run-lock"' EXIT
   qemu-img info --output=json "$DISK" | python3 -c 'import json,sys; d=json.load(sys.stdin); sys.exit(0 if d.get("format")=="qcow2" and not d.get("backing-filename") and not d.get("format-specific",{}).get("data",{}).get("data-file") else 2)'
   args=(-machine q35,accel=hvf -cpu host -m 6144 -smp 4
         -drive "file=$DISK,format=qcow2,if=virtio,discard=unmap"
         -nic "user,model=virtio-net-pci,hostfwd=tcp:127.0.0.1:2222-:22"
         -vga std -display cocoa -no-reboot)
   if [ "$1" = install ]; then
     [ "${DIOE_CONFIRM_INSTALL:-}" = YES ] || fail "Set DIOE_CONFIRM_INSTALL=YES to attach writable disk to installer"
     [ -f "$ISO" ] || fail "ISO missing"
     [ -n "${DIOE_ISO_SHA256:-}" ] || fail "Set trusted ISO digest"
     actual=$(shasum -a 256 "$ISO" | awk '{print $1}')
     [ "$actual" = "$DIOE_ISO_SHA256" ] || fail "ISO checksum mismatch"
     args+=(-cdrom "$ISO" -boot d)
   else
     args+=(-boot c)
   fi
   qemu-system-x86_64 "${args[@]}"
   ;;
 *) fail "Usage: $0 status|init|live|install|start" ;;
esac
