# Hardware validation: MacBookPro16,1

## Inventory

| Component | Reported hardware | State |
|---|---|---|
| CPU | Intel Core i7, 6 cores | Inventory only |
| RAM | 16 GB | Inventory only |
| iGPU | Intel UHD Graphics 630 | Linux test pending |
| dGPU | AMD Radeon Pro 5500M, 4 GB | Linux test pending |
| Internal display | Retina 3072 x 1920 | Linux test pending |
| Storage | 500 GB internal SSD | Linux test pending |
| T2 | Apple T2 platform | Firmware workflow pending |
| Wi-Fi, Bluetooth, audio, input, USB-C | Apple-specific integration | Linux test pending |

## Installation strategy

First target is macOS + Linux dual boot. Keep macOS until data backup, firmware preservation, Linux functionality and recovery are verified. The downloaded `linuxmint-22.3-mate-64bit.iso` is standard Mint, not T2-Mint. Use the official T2-Mint release for T2-specific installation work.

## Live-session checklist

- [ ] EFI boot from prepared media
- [ ] Internal Retina display and stable resolution
- [ ] Keyboard and trackpad
- [ ] Wi-Fi and firmware availability
- [ ] Bluetooth
- [ ] USB-C and Thunderbolt peripherals
- [ ] Audio output and microphone
- [ ] Internal SSD detected, with no unsafe APFS writes
- [ ] AMDGPU stability under light desktop/video use
- [ ] Suspend/resume
- [ ] Thermal behavior and fan control

Do not assume the Intel iGPU independently drives the internal panel or that the Radeon supports the desired compute backend. Establish the display path and driver behavior empirically.

Follow current T2-Mint release instructions for firmware retrieval while macOS remains installed. Do not commit extracted firmware.

References:
- https://github.com/t2linux/T2-Mint
- https://github.com/t2linux/T2-Mint/releases
- https://wiki.t2linux.org/state/
- https://wiki.t2linux.org/guides/wifi-bluetooth/
