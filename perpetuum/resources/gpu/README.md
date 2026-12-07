# PCI display discovery
Read-only Linux sysfs inventory. Enumerates PCI display-class devices, vendor/device IDs, bound driver and optional driver-reported total VRAM. Unknown values remain null. Does not detect non-PCI accelerators, free VRAM, compute API support, device passthrough or actual inference readiness. Use trusted sysfs paths only. No driver loading or hardware changes.
