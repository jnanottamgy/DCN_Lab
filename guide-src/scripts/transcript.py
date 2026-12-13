"""Run a program in a pseudo-terminal, typing the given input lines, and save the
screen transcript (so typed input appears inline exactly like in a real terminal)."""
import os, pty, sys, time, select, subprocess

def run(cmd, lines, cwd=None, delay=0.15):
    master, slave = pty.openpty()
    p = subprocess.Popen(cmd, stdin=slave, stdout=slave, stderr=slave, cwd=cwd, close_fds=True)
    os.close(slave)
    out = b""
    def drain(t):
        nonlocal out
        end = time.time() + t
        while time.time() < end:
            r, _, _ = select.select([master], [], [], 0.05)
            if r:
                try:
                    data = os.read(master, 4096)
                except OSError:
                    return
                if not data:
                    return
                out += data
    drain(0.3)
    for line in lines:
        os.write(master, (line + "\n").encode())
        drain(delay)
    drain(0.6)
    p.wait(timeout=10)
    drain(0.2)
    os.close(master)
    return out.decode(errors="replace").replace("\r\n", "\n").replace("\r", "")

if __name__ == "__main__":
    outfile, cwd, *rest = sys.argv[1:]
    sep = rest.index("--")
    cmd, lines = rest[:sep], rest[sep + 1:]
    text = run(cmd, lines, cwd=cwd)
    open(outfile, "w").write(text)
    print(text)
