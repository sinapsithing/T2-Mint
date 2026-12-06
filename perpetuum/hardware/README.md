# Hardware foundation
The Apple T2 profile is an inventory expectation, not a compatibility certification.
Run dioe-overlay inspect from a T2-Mint live session and compare PCI devices and bound drivers with apple-t2/profile.json.
A bound driver does not prove functionality. Test internal display, keyboard, trackpad, Wi-Fi, Bluetooth, audio and suspend manually.
Preserve macOS and back up data and firmware before any partition changes.
Use upstream guidance: https://wiki.t2linux.org/ and https://github.com/t2linux/T2-Mint/releases.
No firmware redistribution, driver installation or disk writes are performed by this module.
