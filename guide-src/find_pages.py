import json, re, subprocess, sys, pathlib
pdf, src = sys.argv[1], pathlib.Path(sys.argv[2])
keys = sorted(set(re.findall(r"\{\{page:([^}]+)\}\}", src.read_text())))
n = int(re.search(r"Pages:\s+(\d+)", subprocess.run(["pdfinfo", pdf], capture_output=True, text=True).stdout).group(1))
texts = {}
for i in range(1, n + 1):
    t = subprocess.run(["pdftotext", "-f", str(i), "-l", str(i), pdf, "-"], capture_output=True, text=True).stdout
    texts[i] = re.sub(r"\s+", " ", t.replace("’", "'"))
out = {}
for k in keys:
    hit = next((i for i in range(2, n + 1) if k in texts[i]), None)
    out[k] = hit
    print(f"{k!r:45} -> {hit}")
missing = [k for k, v in out.items() if v is None]
pathlib.Path(sys.argv[3]).write_text(json.dumps(out))
sys.exit(1 if missing else 0)
