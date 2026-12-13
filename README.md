# DCN Lab (CSL56) internal prep

**Open [`DCN_Lab_Internal_Survival_Guide.pdf`](DCN_Lab_Internal_Survival_Guide.pdf)**: 44 pages covering how the exam
works, all 14 question-bank pairs, every Part A program, Wireshark procedures and answers,
NS3 write-ups with real results, viva Q&A and a one-page cheat sheet.

| Folder | What's inside |
|---|---|
| `programs/c/` | Part A programs, tested with gcc 13: `bellman.c`, `dijkstra.c`, `crc.c`, `hamming.c`, `tcp/server.c` + `tcp/client.c`, `udp/server.c` + `udp/client.c` |
| `programs/ns3/` | Part B NS3 programs, tested on ns-3.39: `cdr-udp.cc`, `tcp-udp.cc`, `ess.cc`, `adhoc.cc`, `tcp-variants.cc` |
| `guide-src/` | Source used to build the PDF (HTML/CSS, diagrams, captured outputs). To rebuild, put the Inter 4.0 TrueType files (from the Inter GitHub release) and JetBrains Mono TTF files in `guide-src/fonts/`. |

## Run a C program

```bash
gcc bellman.c -o bellman && ./bellman
```

For the sockets, start the server first in one terminal, then the client in another:

```bash
gcc server.c -o server && ./server
```

```bash
gcc client.c -o client && ./client
```

## Run an NS3 program

Copy the file into `scratch/` of your NS3 folder, then run it from that folder:

```bash
cp programs/ns3/cdr-udp.cc ~/ns-allinone-3.39/ns-3.39/scratch/
```

```bash
cd ~/ns-allinone-3.39/ns-3.39 && ./ns3 run "scratch/cdr-udp --bandwidth=5Mbps"
```
