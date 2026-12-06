#!/usr/bin/env python3
"""Simulate package resolution without installing or updating packages."""
import json
import pathlib
import subprocess
import sys
import re
def main():
    if len(sys.argv)!=3:
        raise ValueError("usage: package_plan.py OVERLAY_EXECUTABLE MANIFEST")
    exe=str(pathlib.Path(sys.argv[1]).resolve(strict=True))
    manifest=sys.argv[2]
    subprocess.run([exe,"preflight",manifest],check=True,stdout=sys.stderr,timeout=10)
    plan=json.loads(subprocess.check_output([exe,"plan",manifest],timeout=10))
    packages=[a["package"] for a in plan["actions"]]
    if any(not re.fullmatch(r"[a-z0-9][a-z0-9+.-]+",p) for p in packages):
        raise ValueError("invalid package")
    if not packages:
        print("No packages requested")
        return 0
    return subprocess.run(["/usr/bin/apt-get","-s","-o","Debug::NoLocking=true","--no-remove","install","--",*packages],timeout=60).returncode
if __name__=="__main__":
    try:
        sys.exit(main())
    except (ValueError,OSError,subprocess.SubprocessError) as e:
        print(str(e),file=sys.stderr)
        sys.exit(2)
