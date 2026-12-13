import html, re, sys, pathlib
ROOT = pathlib.Path(__file__).parent
PROG = pathlib.Path(__file__).parent.parent / "programs"
OUT = ROOT / "out"
PARTS = ["cover", "format", "partA", "wireshark", "ns3", "viva", "cheat", "appendix"]

def code_block(text, lang="c"):
    lines = []
    for raw in text.rstrip("\n").split("\n"):
        esc = html.escape(raw)
        if "// ADDED" in raw or "ADDED:" in raw and raw.strip().startswith("//"):
            esc = f'<span class="add">{esc}</span>'
        elif "// CHANGED" in raw:
            esc = f'<span class="chg">{esc}</span>'
        elif "// DELETED" in raw:
            esc = f'<span class="del">{esc}</span>'
        lines.append(esc)
    return '<pre class="code">' + "\n".join(lines) + "</pre>"

def excerpt(path, start, end):
    src = (PROG / path).read_text().split("\n")
    s = next(i for i, l in enumerate(src) if start in l)
    e = next(i for i, l in enumerate(src) if i >= s and end in l)
    return "\n".join(src[s:e + 1])

def term_block(text):
    out = []
    for raw in text.expandtabs(8).rstrip("\n").split("\n"):
        esc = html.escape(raw)
        m = re.match(r"^(Enter[^:]*:\s)(\S.*)$", raw)
        if m:
            esc = html.escape(m.group(1)) + f'<span class="in">{html.escape(m.group(2))}</span>'
        elif re.match(r"^-?[0-9]+( -?[0-9]+)*$", raw.strip()) and "\t" not in raw and raw.strip():
            esc = f'<span class="in">{esc}</span>'
        out.append(esc)
    return '<pre class="term">' + "\n".join(out) + "</pre>"

import json
PAGES = json.loads((ROOT / "pages.json").read_text()) if (ROOT / "pages.json").exists() and "--pages" in sys.argv else {}

def render(s):
    s = re.sub(r"\{\{page:([^}]+)\}\}", lambda m: str(PAGES.get(m.group(1), "00")), s)
    s = re.sub(r"\{\{code:([^}]+)\}\}", lambda m: code_block((PROG / m.group(1)).read_text()), s)
    s = re.sub(r"\{\{excerpt:([^|]+)\|([^|]+)\|([^}]+)\}\}", lambda m: code_block(excerpt(m.group(1), m.group(2), m.group(3))), s)
    s = re.sub(r"\{\{out:([^}]+)\}\}", lambda m: term_block((OUT / m.group(1)).read_text()), s)
    s = re.sub(r"\{\{svg:([^}]+)\}\}", lambda m: (ROOT / "src" / "svg" / m.group(1)).read_text(), s)
    return s

raw = "\n".join((ROOT / "src" / f"{p}.html").read_text() for p in PARTS if (ROOT / "src" / f"{p}.html").exists())

def add_links(s):
    toc_end = s.index("</section>")
    head, rest = s[:toc_end], s[toc_end:]
    entries = re.findall(r'<div class="e"><span>(.*?)</span><b>\{\{page:([^}]+)\}\}</b></div>', head)
    for i, (label, key) in enumerate(entries):
        sid = f"sec-{i}"
        # first h1/h2 after the cover whose visible text contains the key
        for m in re.finditer(r"<(h1|h2)([^>]*)>(.*?)</\1>", rest, flags=re.S):
            text = html.unescape(re.sub(r"<[^>]+>", "", m.group(3)))
            if key in text and "id=" not in m.group(2):
                rest = rest[:m.start()] + f'<{m.group(1)}{m.group(2)} id="{sid}">' + m.group(3) + f"</{m.group(1)}>" + rest[m.end():]
                break
        else:
            print("WARNING: no heading for", key)
        head = head.replace(f'<div class="e"><span>{label}</span><b>{{{{page:{key}}}}}</b></div>',
                            f'<a class="e" href="#{sid}"><span>{label}</span><b>{{{{page:{key}}}}}</b></a>', 1)
    return head + rest

body = render(add_links(raw))
css = (ROOT / "src" / "style.css").read_text()
doc = f"""<!DOCTYPE html><html lang="en"><head><meta charset="utf-8"><title>DCN Lab Internal - Survival Guide</title>
<style>{css}</style></head><body>{body}</body></html>"""
(ROOT / "guide.html").write_text(doc)
print("guide.html written", len(doc), "bytes")
