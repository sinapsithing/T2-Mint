import hashlib,json,pathlib,subprocess,sys,tempfile
with tempfile.TemporaryDirectory() as d:
    root=pathlib.Path(d)
    source=root/"fixture.iso"
    source.write_bytes(b"synthetic test fixture")
    workspace=root/"work"
    workspace.mkdir()
    digest=hashlib.sha256(source.read_bytes()).hexdigest()
    def run(*args):
        return subprocess.run([sys.argv[1],*map(str,args)],capture_output=True,text=True)
    r=run("plan",source,digest,workspace)
    assert r.returncode==0,r.stderr
    assert json.loads(r.stdout)["build_authorized"] is False
    assert run("plan",source,"0"*64,workspace).returncode==2
    assert run("build",source,digest,workspace).returncode==2
    assert not list(workspace.iterdir())
    (workspace/"occupied").touch()
    assert run("plan",source,digest,workspace).returncode==2
