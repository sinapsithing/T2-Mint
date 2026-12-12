"""Snapshot admission policy, not a snapshot executor."""
def plan(state):
    return {"allowed": state == "ready", "requires_shutdown": True,
            "requires_external_backup": True,
            "note": "Snapshots consume host storage and are not backups."}
