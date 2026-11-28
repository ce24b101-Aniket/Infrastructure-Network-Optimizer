# C++ command-line planner

`main.cpp` is a standalone C++17 program. It reads a weighted undirected graph, prints a minimum spanning forest using Kruskal, and independently calculates the cost with Prim.

## Compile

From the repository root:

```bash
g++ -std=c++17 -O2 -Wall -Wextra -pedantic backend/cpp/main.cpp -o gridline
./gridline < backend/cpp/sample-input.txt
```

With MinGW on Windows:

```powershell
g++ -std=c++17 -O2 -Wall -Wextra -pedantic backend/cpp/main.cpp -o gridline.exe
Get-Content backend/cpp/sample-input.txt | .\gridline.exe
```

The first input line is `site-count link-count`. Each remaining line is `from-site to-site cost`; site IDs begin at zero. Costs must be non-negative and link endpoints must be different valid sites. The CLI allows up to 1,000,000 sites and 5,000,000 candidate links.

## Algorithms

- **Kruskal:** sort links by cost and use path compression plus union by rank to skip cycles. Time: `O(E log E)`.
- **Prim:** grow each component using a min-priority queue of candidate links. Time: `O(E log V)`.
- **Disconnected graph:** return a minimum spanning forest and report the number of separate components. A complete network cannot be made from the listed links alone.

`V` is the site count and `E` is the candidate link count. The C++ program is a command-line backend component; GitHub Pages serves only the browser worksheet.
