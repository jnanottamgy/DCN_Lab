import math, pathlib, sys
OUT = pathlib.Path(sys.argv[1]); OUT.mkdir(parents=True, exist_ok=True)
INK, MUTED, BLUE, ORANGE, GREEN, LINE = "#1b1b1b", "#5f6368", "#1f6fcf", "#e8710a", "#137333", "#9aa0a6"

def defs():
    m = []
    for name, col in [("ink", INK), ("blue", BLUE), ("orange", ORANGE), ("muted", MUTED), ("green", GREEN)]:
        m.append(f'<marker id="ah-{name}" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="7" markerHeight="7" orient="auto-start-reverse"><path d="M0,0 L10,5 L0,10 z" fill="{col}"/></marker>')
    return "<defs>" + "".join(m) + "</defs>"

def svg(w, h, body, scale=1.0):
    return (f'<svg xmlns="http://www.w3.org/2000/svg" width="{w*scale:.0f}" height="{h*scale:.0f}" viewBox="0 0 {w} {h}">'
            + defs() + body + "</svg>")

def text(x, y, s, size=10, anchor="middle", color=INK, weight=400, italic=False):
    st = ' font-style="italic"' if italic else ""
    return f'<text x="{x}" y="{y}" font-size="{size}" text-anchor="{anchor}" fill="{color}" font-weight="{weight}"{st}>{s}</text>'

def node(x, y, label, r=14, fill="#ffffff", sub=None):
    s = f'<circle cx="{x}" cy="{y}" r="{r}" fill="{fill}" stroke="{INK}" stroke-width="1.4"/>' + text(x, y + 3.6, label, 10.5, weight=650)
    return s

def arrow(x1, y1, x2, y2, color=INK, mk="ink", width=1.4, dash=None, r1=0, r2=0):
    d = math.hypot(x2 - x1, y2 - y1); ux, uy = (x2 - x1) / d, (y2 - y1) / d
    sx, sy, ex, ey = x1 + ux * r1, y1 + uy * r1, x2 - ux * r2, y2 - uy * r2
    da = f' stroke-dasharray="{dash}"' if dash else ""
    me = f' marker-end="url(#ah-{mk})"' if mk else ""
    return f'<line x1="{sx:.1f}" y1="{sy:.1f}" x2="{ex:.1f}" y2="{ey:.1f}" stroke="{color}" stroke-width="{width}"{da}{me}/>'

def graph(nodes, edges, directed, w, h, name, r=14, loff=None):
    body = []
    loff = loff or {}
    for (u, v, wt) in edges:
        (x1, y1), (x2, y2) = nodes[u], nodes[v]
        body.append(arrow(x1, y1, x2, y2, r1=r, r2=r + (1 if directed else 0), mk="ink" if directed else None, width=1.3))
        mx, my = (x1 + x2) / 2, (y1 + y2) / 2
        d = math.hypot(x2 - x1, y2 - y1); px, py = -(y2 - y1) / d, (x2 - x1) / d
        k = loff.get((u, v), 9)
        body.append(f'<rect x="{mx + px*k - 11:.1f}" y="{my + py*k - 8:.1f}" width="22" height="13" rx="3" fill="#fff"/>')
        body.append(text(f"{mx + px*k:.1f}", f"{my + py*k + 2.5:.1f}", wt, 9.5, color=BLUE, weight=700))
    for k, (x, y) in nodes.items():
        body.append(node(x, y, str(k), r))
    (OUT / name).write_text(svg(w, h, "".join(body)))

# A1 Bellman-Ford example (lab manual graph, vertices renumbered 0-4)
graph({0: (30, 80), 1: (135, 25), 2: (135, 135), 3: (250, 25), 4: (250, 135)},
      [(0, 1, "6"), (0, 2, "5"), (2, 1, "-2"), (1, 3, "-1"), (2, 3, "4"), (3, 4, "3"), (2, 4, "3")],
      True, 285, 160, "bf_graph.svg", loff={(2, 1): -12, (0, 1): -10, (0, 2): 10, (2, 3): -10})
# A1 negative cycle example
graph({0: (30, 70), 1: (130, 25), 2: (130, 115), 3: (230, 70)},
      [(0, 1, "4"), (0, 2, "5"), (2, 1, "7"), (1, 3, "7"), (3, 2, "-15")],
      True, 260, 140, "bf_neg.svg", loff={(2, 1): -12, (0, 1): -10, (0, 2): 10, (1, 3): -10, (3, 2): -12})
# A2 Dijkstra example (undirected)
graph({0: (30, 80), 1: (130, 22), 2: (240, 22), 3: (130, 128), 4: (240, 128)},
      [(0, 1, "10"), (0, 3, "30"), (1, 2, "50"), (2, 3, "20"), (2, 4, "10"), (3, 4, "60")],
      False, 275, 190, "dj_graph.svg", loff={(0, 1): -10, (0, 3): 10, (2, 3): 10})
_dj = (OUT / "dj_graph.svg").read_text()
_curve = (f'<path d="M 36 93 Q 120 215 228 138" fill="none" stroke="{INK}" stroke-width="1.3"/>'
          f'<rect x="96" y="160" width="26" height="13" rx="3" fill="#fff"/>' + text(109, 170.5, "100", 9.5, color=BLUE, weight=700))
(OUT / "dj_graph.svg").write_text(_dj.replace("</defs>", "</defs>" + _curve, 1))

# A5 socket call flow (TCP)
def box(x, y, label, w=74, h=20, fill="#fff"):
    return f'<rect x="{x-w/2}" y="{y-h/2}" width="{w}" height="{h}" rx="4" fill="{fill}" stroke="{INK}" stroke-width="1.2"/>' + text(x, y + 3.6, label, 9.5, weight=600)
b = [text(70, 14, "CLIENT", 9.5, color=MUTED, weight=700), text(300, 14, "SERVER", 9.5, color=MUTED, weight=700)]
srv = ["socket()", "bind()", "listen()", "accept()", "read()", "write()", "close()"]
for i, s in enumerate(srv):
    b.append(box(300, 34 + i * 30, s))
    if i: b.append(arrow(300, 34 + (i - 1) * 30 + 10, 300, 34 + i * 30 - 10, mk="ink", width=1.1))
cli = {"socket()": 34, "connect()": 124, "write()": 154, "read()": 184, "close()": 214}
prev = None
for s, y in cli.items():
    b.append(box(70, y, s))
    if prev: b.append(arrow(70, prev + 10, 70, y - 10, mk="ink", width=1.1))
    prev = y
b.append(arrow(107, 124, 263, 124, color=BLUE, mk="blue", width=1.3, dash="4 3"))
b.append(text(185, 118, "3-way handshake", 8.5, color=BLUE))
b.append(arrow(107, 154, 263, 154, color=BLUE, mk="blue", width=1.3))
b.append(text(185, 148, "file name", 8.5, color=BLUE))
b.append(arrow(263, 184, 107, 184, color=ORANGE, mk="orange", width=1.3))
b.append(text(185, 178, "file contents", 8.5, color=ORANGE))
b.append(text(372, 34 + 3, "create endpoint", 8, anchor="start", color=MUTED))
b.append(text(372, 64 + 3, "IP + port 8080", 8, anchor="start", color=MUTED))
b.append(text(372, 94 + 3, "wait for clients", 8, anchor="start", color=MUTED))
b.append(text(372, 124 + 3, "new socket per client", 8, anchor="start", color=MUTED))
b.append(text(372, 154 + 3, "fopen + fread file", 8, anchor="start", color=MUTED))
(OUT / "sock_flow.svg").write_text(svg(470, 232, "".join(b)))

# W5 DHCP DORA
d = [text(60, 14, "CLIENT (no IP yet)", 9.5, color=MUTED, weight=700), text(400, 14, "DHCP SERVER", 9.5, color=MUTED, weight=700),
     f'<line x1="60" y1="22" x2="60" y2="196" stroke="{LINE}" stroke-width="1.5"/>', f'<line x1="400" y1="22" x2="400" y2="196" stroke="{LINE}" stroke-width="1.5"/>']
msgs = [("1. DHCP DISCOVER", "0.0.0.0:68 → 255.255.255.255:67 (broadcast)", True, BLUE, "blue"),
        ("2. DHCP OFFER", "server IP:67 → offered IP / broadcast :68", False, ORANGE, "orange"),
        ("3. DHCP REQUEST", "0.0.0.0:68 → 255.255.255.255:67 (broadcast)", True, BLUE, "blue"),
        ("4. DHCP ACK", "server IP:67 → client IP / broadcast :68", False, ORANGE, "orange")]
for i, (m, s, right, col, mk) in enumerate(msgs):
    y = 48 + i * 40
    d.append(arrow(60, y, 400, y, color=col, mk=mk, width=1.5) if right else arrow(400, y, 60, y, color=col, mk=mk, width=1.5))
    d.append(text(230, y - 6, m, 9.5, color=INK, weight=700))
    d.append(text(230, y + 12, s, 8.3, color=MUTED))
(OUT / "dora.svg").write_text(svg(460, 205, "".join(d)))

# N1 CDR over UDP
n = []
xs = [70, 250, 430]
for i in range(2):
    n.append(f'<line x1="{xs[i]+16}" y1="70" x2="{xs[i+1]-16}" y2="70" stroke="{INK}" stroke-width="2.2"/>')
    n.append(text((xs[i] + xs[i + 1]) / 2, 62, "10 Mbps, 2 ms (duplex)", 8.8, color=INK))
    n.append(text((xs[i] + xs[i + 1]) / 2, 86, ["10.1.1.0/24", "10.1.2.0/24"][i], 8.8, color=MUTED))
    n.append(text((xs[i] + xs[i + 1]) / 2, 99, "DropTail queue: 100p", 8.2, color=MUTED, italic=True))
for i, x in enumerate(xs):
    n.append(node(x, 70, f"n{i}", 16))
n.append(text(70, 108, "10.1.1.1", 8.5, color=MUTED)); n.append(text(430, 108, "10.1.2.2", 8.5, color=MUTED))
n.append(text(70, 124, "OnOff app (UDP)", 9, weight=650)); n.append(text(70, 136, "CDR 50 Mbps, 1448 B", 8.5, color=MUTED))
n.append(text(430, 124, "PacketSink (UDP :7)", 9, weight=650)); n.append(text(430, 136, "receives packets", 8.5, color=MUTED))
n.append(text(250, 124, "router (forwards)", 8.8, color=MUTED))
n.append(arrow(80, 30, 420, 30, color=BLUE, mk="blue", width=1.6, dash="6 4"))
n.append(text(250, 24, "UDP flow n0 → n2 (offered load 50 Mbps > link 10 Mbps → drops)", 8.8, color=BLUE, weight=600))
(OUT / "topo_cdr.svg").write_text(svg(500, 145, "".join(n)))

# N2 TCP + UDP 4-node
t = []
P = {"n0": (70, 40), "n1": (70, 150), "n2": (250, 95), "n3": (430, 95)}
def link(a, b, lab, lx, ly):
    (x1, y1), (x2, y2) = P[a], P[b]
    t.append(arrow(x1, y1, x2, y2, mk=None, width=2.2, r1=16, r2=16))
    t.append(text(lx, ly, lab, 8.5, color=MUTED))
link("n0", "n2", "10.1.1.0", 150, 52); link("n1", "n2", "10.1.2.0", 150, 146); link("n2", "n3", "10.1.3.0", 340, 110)
t.append(text(250, 188, "all links: 10 Mbps, 2 ms", 8.5, color=MUTED))
for k, (x, y) in P.items():
    t.append(node(x, y, k, 16))
t.append(text(70, 15, "TCP OnOff (source)", 8.8, color=BLUE, weight=650))
t.append(text(70, 182, "UDP OnOff (source)", 8.8, color=ORANGE, weight=650))
t.append(text(430, 128, "TCP sink :7", 8.8, color=BLUE, weight=650)); t.append(text(430, 141, "UDP sink :9", 8.8, color=ORANGE, weight=650))
t.append(text(430, 156, "10.1.3.2", 8.5, color=MUTED))
t.append(f'<path d="M 95 30 Q 260 40 412 80" fill="none" stroke="{BLUE}" stroke-width="1.5" stroke-dasharray="6 4" marker-end="url(#ah-blue)"/>')
t.append(f'<path d="M 95 163 Q 260 160 412 112" fill="none" stroke="{ORANGE}" stroke-width="1.5" stroke-dasharray="6 4" marker-end="url(#ah-orange)"/>')
(OUT / "topo_tcpudp.svg").write_text(svg(500, 196, "".join(t)))

# N3 ESS (third.cc)
e = []
e.append(f'<ellipse cx="138" cy="84" rx="136" ry="54" fill="#f3f7fd" stroke="{BLUE}" stroke-width="1.2" stroke-dasharray="5 4"/>')
e.append(text(138, 21, "BSS: Wi-Fi 10.1.3.0, SSID \u201cns-3-ssid\u201d", 8.6, color=BLUE, weight=650))
for i, (x, lab) in enumerate([(40, "n5"), (95, "n6"), (150, "n7")]):
    e.append(node(x, 84, lab, 15))
    e.append(text(x, 110, "STA", 8, color=MUTED))
e.append(node(225, 84, "n0", 16)); e.append(text(225, 112, "AP", 8.5, color=INK, weight=650))
e.append(text(40, 62, "source", 8.4, color=GREEN, weight=650))
e.append(f'<line x1="241" y1="84" x2="324" y2="84" stroke="{INK}" stroke-width="2.2"/>')
e.append(text(300, 76, "P2P 5 Mbps", 8.4, color=INK)); e.append(text(300, 98, "10.1.1.0", 8.4, color=MUTED))
xs = [340, 400, 460, 520]
for i, x in enumerate(xs):
    e.append(f'<line x1="{x}" y1="100" x2="{x}" y2="126" stroke="{INK}" stroke-width="1.6"/>')
    e.append(node(x, 84, f"n{i+1}", 15))
e.append(f'<line x1="330" y1="126" x2="530" y2="126" stroke="{INK}" stroke-width="3"/>')
e.append(text(430, 142, "LAN (CSMA) 10.1.2.0, 100 Mbps", 8.6, color=INK, weight=650))
e.append(text(520, 52, "PacketSink :7", 8.6, color=GREEN, weight=650)); e.append(text(520, 63, "10.1.2.4", 8.3, color=MUTED))
e.append(text(410, 21, "distribution system = wired backbone (P2P + LAN)", 8.3, color=MUTED, italic=True))
e.append(f'<path d="M 40 132 Q 290 215 520 146" fill="none" stroke="{GREEN}" stroke-width="1.5" stroke-dasharray="6 4" marker-end="url(#ah-green)"/>')
e.append(text(290, 196, "UDP OnOff 50 Mbps: STA n5 \u2192 AP n0 \u2192 P2P \u2192 LAN \u2192 n4", 8.6, color=GREEN, weight=600))
(OUT / "topo_ess.svg").write_text(svg(560, 205, "".join(e)))

# N4 ad hoc
a = []
a.append(f'<rect x="20" y="18" width="380" height="150" rx="14" fill="#fafbfc" stroke="{LINE}" stroke-width="1.2" stroke-dasharray="5 4"/>')
a.append(text(210, 34, "802.11b ad hoc (IBSS): no access point, DsssRate1Mbps, 10.1.1.0/24", 8.6, color=MUTED, weight=600))
Q = {"n0": (90, 70), "n1": (330, 70), "n2": (90, 135), "n3": (330, 135)}
ips = {"n0": "10.1.1.1", "n1": "10.1.1.2", "n2": "10.1.1.3", "n3": "10.1.1.4"}
for k, (x, y) in Q.items():
    a.append(node(x, y, k, 15))
    a.append(text(x + (-40 if x < 200 else 40), y + 4, ips[k], 8.4, color=MUTED))
a.append(arrow(106, 70, 314, 70, color=BLUE, mk="blue", width=1.8, dash="6 4"))
a.append(text(210, 62, "Flow 1: UDP OnOff → PacketSink :7", 8.6, color=BLUE, weight=650))
a.append(arrow(106, 135, 314, 135, color=ORANGE, mk="orange", width=1.8, dash="6 4"))
a.append(text(210, 127, "Flow 2: UDP OnOff → PacketSink :7", 8.6, color=ORANGE, weight=650))
(OUT / "topo_adhoc.svg").write_text(svg(420, 178, "".join(a)))

# N5 TCP variants dumbbell
v = []
v.append(f'<line x1="96" y1="70" x2="234" y2="70" stroke="{INK}" stroke-width="2.4"/>')
v.append(f'<line x1="266" y1="70" x2="404" y2="70" stroke="{INK}" stroke-width="2.4"/>')
v.append(text(165, 62, "access: 10 Mbps, 45 ms", 8.6)); v.append(text(165, 84, "10.0.1.0", 8.4, color=MUTED))
v.append(text(335, 62, "bottleneck: 2 Mbps, 0.01 ms", 8.6, weight=650)); v.append(text(335, 84, "10.0.2.0", 8.4, color=MUTED))
v.append(node(80, 70, "S", 16)); v.append(node(250, 70, "G", 16)); v.append(node(420, 70, "D", 16))
v.append(text(80, 103, "source (node 1)", 8.6, weight=650)); v.append(text(80, 115, "BulkSend (FTP) over TCP", 8.3, color=MUTED))
v.append(text(250, 103, "gateway (node 0)", 8.6, weight=650)); v.append(text(250, 115, "router + queue", 8.3, color=MUTED))
v.append(text(420, 103, "sink (node 2)", 8.6, weight=650)); v.append(text(420, 115, "PacketSink :50000", 8.3, color=MUTED))
v.append(arrow(80, 30, 420, 30, color=BLUE, mk="blue", width=1.6, dash="6 4"))
v.append(text(250, 24, "TCP flow (variant chosen with --transport_prot)", 8.8, color=BLUE, weight=600))
v.append(text(250, 140, "--num_flows=N adds N sources and N sinks around the same gateway (n = 2N + 1 nodes)", 8.3, color=MUTED, italic=True))
(OUT / "topo_tcpv.svg").write_text(svg(500, 150, "".join(v)))
print("svgs:", sorted(p.name for p in OUT.glob("*.svg")))
