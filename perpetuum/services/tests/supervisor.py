import subprocess
import sys
import selectors

binary = sys.argv[1]
assert subprocess.check_output([binary, "--version"], text=True).startswith("dioe-supervisor ")
assert subprocess.run([binary, "--invalid"]).returncode == 2
with subprocess.Popen([binary], stdout=subprocess.PIPE, text=True) as process:
    try:
        with selectors.DefaultSelector() as selector:
            selector.register(process.stdout, selectors.EVENT_READ)
            assert selector.select(timeout=5), "startup timeout"
            assert "lifecycle ready" in process.stdout.readline()
        process.terminate()
        assert process.wait(timeout=5) == 0
        assert "stopped" in process.stdout.read()
    finally:
        if process.poll() is None:
            process.kill()
            process.wait()
