import re, subprocess, sys, pathlib
from pypdf import PdfReader
pdf = sys.argv[1]; prog = pathlib.Path(__file__).resolve().parent.parent.parent / "programs"
FOOT = re.compile(r"DCN Lab Internal \(CSL56\).*?page \d+ / \d+", re.S)
def norm(t):
    t = FOOT.sub(" ", t)
    return re.sub(r"\s+", "", t)
r = PdfReader(pdf)
pyp = "\n".join(p.extract_text() for p in r.pages)
pop = subprocess.run(["pdftotext", "-raw", pdf, "-"], capture_output=True, text=True).stdout
pua = [c for c in pyp if 0xE000 <= ord(c) <= 0xF8FF]
print("pypdf private-use chars:", len(pua))
for name, text in [("pypdf", pyp), ("pdftotext", pop)]:
    bad = [s for s in ["&=", "&/", "&+"] if s in text]
    good = all(s in text for s in ["v == -1", "i++", "// Relax", "!= 9999", "it->second"])
    print(f"{name}: operators intact={good}, ligature artifacts={bad}")
files = ["c/bellman.c", "c/dijkstra.c", "c/crc.c", "c/hamming.c", "c/tcp/server.c", "c/tcp/client.c",
         "c/udp/server.c", "c/udp/client.c", "ns3/cdr-udp.cc", "ns3/tcp-udp.cc", "ns3/ess.cc", "ns3/adhoc.cc"]
for name, text in [("pypdf", pyp), ("pdftotext", pop)]:
    n = norm(text)
    res = {f: norm((prog / f).read_text()) in n for f in files}
    print(f"{name}: full source found verbatim (ignoring whitespace): {sum(res.values())}/{len(files)}",
          [f for f, ok in res.items() if not ok] or "")
