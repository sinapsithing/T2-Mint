# Virtual Node Manager
Research prototype for Intel macOS. No host partition changes.
Run bash preflight-macos.sh, then bash dioe-vm.sh status.
The live launcher requires a trusted ISO digest and does not attach a disk.
Run python3 node.py status after creating the VM directory.
Run python3 -m unittest discover -s tests from this directory.
120 GiB is logical capacity, not reserved physical space.
40/20/10 GiB thresholds are advisory admission policy, not runtime quotas.
Reclaim and snapshot commands only produce plans. Never compact a running VM.
SSH example is inactive until guest SSH and loopback port forwarding are configured.
No persistent install, live resource enforcement or hardware certification yet.
