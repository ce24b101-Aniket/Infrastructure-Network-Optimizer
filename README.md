# Infrastructure Network Optimizer

## Overview

Infrastructure Network Optimizer is a C++ application that determines the most cost-effective way to connect multiple locations in a transportation, utility, or infrastructure network. The project uses Kruskal's Algorithm and Disjoint Set Union (DSU) to generate a Minimum Spanning Tree (MST), minimizing the total construction cost while ensuring full connectivity.

## Problem Statement

In infrastructure planning, connecting cities, villages, substations, or water distribution points requires minimizing construction costs while maintaining network connectivity. This project models the network as a weighted graph and computes the optimal set of connections with the least total cost.

## Features

* Minimum Spanning Tree (MST) generation
* Infrastructure cost optimization
* Graph-based network modeling
* Cycle detection using Disjoint Set Union (DSU)
* Efficient edge sorting and selection
* Total network cost computation

## Technologies Used

* C++
* STL (Vector, Sort)
* Graph Algorithms
* Kruskal's Algorithm
* Disjoint Set Union (DSU)
* Greedy Algorithms

## Core Concepts

### Minimum Spanning Tree (MST)

The project finds a subset of network connections that connects all nodes while minimizing the total infrastructure cost.

### Kruskal's Algorithm

A greedy algorithm that repeatedly selects the lowest-cost connection while avoiding cycles.

### Disjoint Set Union (DSU)

DSU efficiently determines whether two nodes belong to the same connected component, preventing cycle formation during MST construction.

## Project Structure

```text
Infrastructure-Network-Optimizer/
│
├── main.cpp
├── README.md
├── sample_input.txt
├── sample_output.txt
└── screenshots/
```

## Sample Input

```text
Village 0 - Village 1 : 10
Village 0 - Village 2 : 6
Village 0 - Village 3 : 5
Village 1 - Village 3 : 15
Village 2 - Village 3 : 4
```

## Sample Output

```text
--- Optimized Infrastructure Network (MST) ---

Village 2 <-> Village 3 | Cost: 4
Village 0 <-> Village 3 | Cost: 5
Village 0 <-> Village 1 | Cost: 10

Total Minimum Infrastructure Cost: 19
```

## Time Complexity

| Operation         | Complexity |
| ----------------- | ---------- |
| Edge Sorting      | O(E log E) |
| DSU Operations    | O(E α(V))  |
| Overall Algorithm | O(E log E) |

where:

* V = Number of vertices
* E = Number of edges
* α(V) = Inverse Ackermann Function (nearly constant)

## Applications

* Road Network Planning
* Water Pipeline Distribution
* Electrical Grid Design
* Telecommunication Networks
* Transportation Infrastructure
* Supply Chain Connectivity

## Future Enhancements

* Prim's Algorithm implementation
* Graph visualization module
* Interactive user-defined networks
* Large-scale infrastructure datasets
* Performance comparison of MST algorithms
* Network reliability analysis

## Learning Outcomes

* Graph representation and traversal
* Greedy algorithm design
* Minimum Spanning Tree optimization
* Disjoint Set Union implementation
* Time complexity analysis
* Infrastructure network modeling

## Resume Skills Demonstrated

* Graph Algorithms
* Kruskal's Algorithm
* Disjoint Set Union (DSU)
* Greedy Algorithms
* STL
* Problem Solving

## Author

Aniket Raval

B.Tech Civil Engineering

Indian Institute of Technology Madras
