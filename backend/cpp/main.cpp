#include <algorithm>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <limits>
#include <numeric>
#include <queue>
#include <stdexcept>
#include <string>
#include <tuple>
#include <vector>

struct Link { int from; int to; std::int64_t cost; };

class DisjointSet {
public:
    explicit DisjointSet(int size) : parent_(static_cast<std::size_t>(size)), rank_(static_cast<std::size_t>(size), 0), components_(size) {
        std::iota(parent_.begin(), parent_.end(), 0);
    }
    int find(int site) {
        if (parent_[site] != site) parent_[site] = find(parent_[site]);
        return parent_[site];
    }
    bool unite(int left, int right) {
        left = find(left); right = find(right);
        if (left == right) return false;
        if (rank_[left] < rank_[right]) std::swap(left, right);
        parent_[right] = left;
        if (rank_[left] == rank_[right]) ++rank_[left];
        --components_;
        return true;
    }
    int components() const { return components_; }
private:
    std::vector<int> parent_;
    std::vector<int> rank_;
    int components_;
};

struct Plan { std::vector<Link> links; int components = 0; std::int64_t cost = 0; };

Plan kruskal(int siteCount, std::vector<Link> links) {
    std::sort(links.begin(), links.end(), [](const Link& a, const Link& b) {
        return std::tie(a.cost, a.from, a.to) < std::tie(b.cost, b.from, b.to);
    });
    DisjointSet sets(siteCount);
    Plan result;
    for (const auto& link : links) {
        if (!sets.unite(link.from, link.to)) continue;
        result.links.push_back(link);
        result.cost += link.cost;
    }
    result.components = sets.components();
    return result;
}

Plan prim(int siteCount, const std::vector<Link>& links) {
    using Entry = std::tuple<std::int64_t, int, int, int>; // cost, from, to, link index
    std::vector<std::vector<int>> adjacency(static_cast<std::size_t>(siteCount));
    for (std::size_t i = 0; i < links.size(); ++i) {
        adjacency[links[i].from].push_back(static_cast<int>(i));
        adjacency[links[i].to].push_back(static_cast<int>(i));
    }
    std::priority_queue<Entry, std::vector<Entry>, std::greater<Entry>> frontier;
    std::vector<bool> visited(static_cast<std::size_t>(siteCount), false);
    Plan result;
    for (int root = 0; root < siteCount; ++root) {
        if (visited[root]) continue;
        ++result.components;
        visited[root] = true;
        for (int index : adjacency[root]) {
            const auto& link = links[index];
            const int next = link.from == root ? link.to : link.from;
            frontier.emplace(link.cost, root, next, index);
        }
        while (!frontier.empty()) {
            const auto [cost, from, to, index] = frontier.top();
            frontier.pop();
            (void)cost;
            if (visited[to]) continue;
            visited[to] = true;
            result.links.push_back(links[index]);
            result.cost += links[index].cost;
            for (int edgeIndex : adjacency[to]) {
                const auto& link = links[edgeIndex];
                const int next = link.from == to ? link.to : link.from;
                if (!visited[next]) frontier.emplace(link.cost, to, next, edgeIndex);
            }
        }
    }
    return result;
}

int main() {
    int siteCount = 0, linkCount = 0;
    std::cout << "GRIDLINE | Infrastructure Network Planner\n"
              << "Enter site count and candidate link count: ";
    if (!(std::cin >> siteCount >> linkCount) || siteCount < 1 || siteCount > 1000000 || linkCount < 0 || linkCount > 5000000) {
        std::cerr << "Input error: sites must be 1..1000000 and links 0..5000000.\n";
        return 1;
    }
    std::vector<Link> links;
    links.reserve(static_cast<std::size_t>(linkCount));
    std::cout << "Enter each candidate as: from-site to-site cost (IDs start at 0)\n";
    for (int i = 0; i < linkCount; ++i) {
        int from = -1, to = -1;
        std::int64_t cost = -1;
        if (!(std::cin >> from >> to >> cost) || from < 0 || from >= siteCount || to < 0 || to >= siteCount || from == to || cost < 0) {
            std::cerr << "Input error: endpoints must be distinct valid IDs and costs must be non-negative.\n";
            return 1;
        }
        links.push_back({from, to, cost});
    }

    const Plan byCost = kruskal(siteCount, links);
    const Plan byFrontier = prim(siteCount, links);
    std::cout << "\nRECOMMENDED MINIMUM-COST CONNECTIONS (Kruskal)\n";
    for (const auto& link : byCost.links)
        std::cout << "Site " << link.from << " <-> Site " << link.to << " | cost " << link.cost << '\n';
    std::cout << "\nTotal cost: " << byCost.cost << '\n'
              << "Sites: " << siteCount << " | Links selected: " << byCost.links.size()
              << " of " << linkCount << " candidates\n";
    if (byCost.components == 1) std::cout << "Connectivity: all sites connected\n";
    else std::cout << "Connectivity: infeasible full connection; " << byCost.components << " components remain\n";
    std::cout << "Algorithm cross-check (Prim): "
              << (byCost.cost == byFrontier.cost && byCost.components == byFrontier.components ? "minimum costs agree" : "MISMATCH — investigate input or implementation")
              << " | cost " << byFrontier.cost << "\n";
    return (byCost.cost == byFrontier.cost && byCost.components == byFrontier.components) ? 0 : 2;
}
