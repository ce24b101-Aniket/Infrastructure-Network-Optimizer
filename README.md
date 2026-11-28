# Gridline | Infrastructure Network Planner

Gridline is an early-stage decision-support application for comparing candidate connections between infrastructure sites. Enter locations and estimated connection costs, then inspect a minimum-cost network, compare two independent graph algorithms, and identify single links whose removal would disconnect the plan.

The problem is modeled as an undirected weighted graph. Kruskal's algorithm uses a Disjoint Set Union structure to build a minimum spanning forest. Prim's algorithm independently grows a forest from a priority queue; the app compares the resulting costs as a sanity check.

> Gridline is an educational planning prototype. It does not model terrain, route geometry, capacity, demand, right-of-way, lifecycle costs, permits, or failure probabilities. It cannot determine whether a proposed route is physically feasible. Validate all inputs and plans with field data and qualified engineering review.

## Use the web planner

Open the deployed site after enabling GitHub Pages (deployment steps below), or run it locally with a static HTTP server:

```bash
python -m http.server 8000
```

Open `http://localhost:8000`. No package install, database, API key, or server-side component is needed. The planner includes two sample networks, editable site names, candidate links and costs, a draggable network diagram, cost and coverage summaries, bridge-link analysis, and a plain-text plan export. The current plan is saved in the browser's local storage on that device.

## Run the C++ command-line planner

Requires a C++17 compiler (g++ or clang++).

```bash
g++ -std=c++17 -O2 -Wall -Wextra -pedantic main.cpp -o gridline
./gridline
```

For Windows with MinGW:

```powershell
g++ -std=c++17 -O2 -Wall -Wextra -pedantic main.cpp -o gridline.exe
./gridline.exe
```

Enter the site count and candidate-link count, then one `from to cost` row per link. Site IDs start at 0. Example:

```text
4 5
0 1 10
0 2 6
0 3 5
1 3 15
2 3 4
```

The CLI validates endpoints and non-negative costs, prints the Kruskal minimum spanning forest, identifies disconnected components, and cross-checks its total against Prim's algorithm.

## Algorithms and complexity

- **Kruskal + DSU:** sort candidate edges by cost; accept an edge only when its endpoints belong to different components. Path compression and union by rank keep DSU operations nearly constant amortized time. Total: `O(E log E)`.
- **Prim + binary heap:** repeatedly select the least-cost edge leaving the current component and add its unvisited endpoint. Total for an adjacency list: `O(E log V)`.
- **Minimum spanning forest:** when the candidate graph is disconnected, the algorithms return a minimum spanning tree for each component and report that a single connected plan is infeasible with the supplied links.
- **Bridge check:** remove each selected link in turn and recount components to identify single-link disconnections. This simple analysis is `O(VE)` and is intended for the interactive planner's small/medium planning graphs.

Here `V` is the number of sites and `E` is the number of candidate connections. Browser timings are indicative only and vary by device and browser.

## Deploy on GitHub Pages

The repository includes a GitHub Actions workflow that publishes the static site when changes are pushed to `main`.

1. Push the project files to the repository's `main` branch.
2. On GitHub, open **Settings → Pages**.
3. In **Build and deployment**, set **Source** to **GitHub Actions**.
4. Open the **Actions** tab and wait for the **Deploy GitHub Pages** workflow to finish.
5. The published URL appears under **Settings → Pages**. For a project repository, it is generally `https://<account>.github.io/<repository>/`.

Subsequent pushes to `main` publish automatically. This is a static application: the C++ CLI is compiled and run separately and is not part of the web deployment.

## Project layout

```text
index.html                    Browser application structure
styles.css                    Responsive application styling
app.js                        Editable graph, Kruskal, Prim, visualization, checks and export
main.cpp                      C++17 command-line planner and algorithm cross-check
.github/workflows/pages.yml   Automatic GitHub Pages deployment
```

## Suggested development sequence

1. Define a graph model: sites are vertices; feasible candidate routes are weighted undirected edges.
2. Implement and validate Kruskal with DSU, including disconnected graphs and invalid inputs.
3. Add Prim independently so the minimum cost can be cross-checked.
4. Build an interface for entering sites, links, and consistent estimated costs.
5. Explain the output: cost, coverage, selected links, connectivity, and assumptions.
6. Add topology checks and export so a planner can review and share a draft.
7. Deploy the static app and improve it with real geospatial, demand, capacity, and lifecycle data only after those domain constraints are defined.
