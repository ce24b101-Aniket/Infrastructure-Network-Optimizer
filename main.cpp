#include <bits/stdc++.h>
using namespace std;

// Structure to represent an edge (Road/Pipe)
struct Edge {
    int src, dest, weight;
};

// Compare function to sort edges based on weight (cost/distance)
bool compareEdges(Edge a, Edge b) {
    return a.weight < b.weight;
}

// Disjoint Set Union (DSU) to detect cycles
struct DSU {
    vector<int> parent;
    DSU(int n) {
        parent.resize(n);
        for (int i = 0; i < n; i++) parent[i] = i;
    }
    int find(int i) {
        if (parent[i] == i) return i;
        return parent[i] = find(parent[i]);
    }
    void unite(int i, int j) {
        int root_i = find(i);
        int root_j = find(j);
        if (root_i != root_j) parent[root_i] = root_j;
    }
};

class NetworkOptimizer {
    int V;
    vector<Edge> edges;

public:
    NetworkOptimizer(int vertices) : V(vertices) {}

    void addConnection(int u, int v, int w) {
        edges.push_back({u, v, w});
    }

    void findMST() {
        // Step 1: Sort all edges in non-decreasing order of weight
        sort(edges.begin(), edges.end(), compareEdges);

        DSU dsu(V);
        vector<Edge> mst;
        int totalCost = 0;

        for (Edge e : edges) {
            // Step 2: Check if adding this edge creates a cycle
            if (dsu.find(e.src) != dsu.find(e.dest)) {
                dsu.unite(e.src, e.dest);
                mst.push_back(e);
                totalCost += e.weight;
            }
        }

        cout << "--- Optimized Infrastructure Network (MST) ---\n";
        for (Edge e : mst) {
            cout << "Village " << e.src << " <-> Village " << e.dest << " | Cost: " << e.weight << endl;
        }
        cout << "Total Minimum Infrastructure Cost: " << totalCost << endl;
    }
};

int main() {
    int numVillages = 5;
    NetworkOptimizer city(numVillages);

    // village1, village2, distance/cost
    city.addConnection(0, 1, 10);
    city.addConnection(0, 2, 6);
    city.addConnection(0, 3, 5);
    city.addConnection(1, 3, 15);
    city.addConnection(2, 3, 4);

    city.findMST();

    return 0;
}