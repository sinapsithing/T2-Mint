import json, pathlib, subprocess, sys, tempfile
exe, manifest = sys.argv[1:]
def run(*args):
    return subprocess.run([exe,*args],capture_output=True,text=True)
base=json.loads(pathlib.Path(manifest).read_text())
with tempfile.TemporaryDirectory() as d:
    p=pathlib.Path(d)/"manifest.json"
    base["packages"]=["cmake","ninja-build"]
    p.write_text(json.dumps(base))
    assert run("validate",str(p)).returncode==0
    a=run("plan",str(p))
    assert a.returncode==0
    assert json.loads(a.stdout)["actions"]==[{"action":"install-package","package":x} for x in base["packages"]]
    assert run("plan",str(p)).stdout==a.stdout
    for bad in [["--help"],["a;rm"],["cmake","cmake"],[42]]:
        base["packages"]=bad
        p.write_text(json.dumps(base))
        assert run("validate",str(p)).returncode==2
    p.write_text('{"mode":"read-only","mode":"read-only"}')
    assert run("validate",str(p)).returncode==2
    assert run("apply",str(p)).returncode==2
    assert run("inspect").returncode==0
