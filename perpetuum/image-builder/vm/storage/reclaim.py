"""Offline reclamation plan only; never edits a disk."""
def plan():
    return {"requires_shutdown": True, "requires_backup": True,
            "steps": ["guest fstrim if supported", "shutdown guest",
                      "verify backup and free capacity",
                      "convert to separate sparse qcow2",
                      "validate new image before manual replacement"],
            "automatic_replacement": False}
