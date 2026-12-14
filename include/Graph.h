#pragma once

#include <limits>
#include <queue>
#include <utility>
#include <vector>

// Undirected weighted graph stored as an adjacency list.
// Vertices are numbered 0 .. vertexCount-1.
class Graph {
private:
    std::vector<std::vector<std::pair<int, int>>> adjacency;  // (to, weight)

    void dfsVisit(int vertex, std::vector<bool>& visited,
                  std::vector<int>& order) const {
        visited[static_cast<std::size_t>(vertex)] = true;
        order.push_back(vertex);
        for (const auto& edge : adjacency[static_cast<std::size_t>(vertex)]) {
            if (!visited[static_cast<std::size_t>(edge.first)]) {
                dfsVisit(edge.first, visited, order);
            }
        }
    }

public:
    explicit Graph(int vertexCount)
        : adjacency(static_cast<std::size_t>(vertexCount)) {}

    int vertexCount() const { return static_cast<int>(adjacency.size()); }

    void addEdge(int from, int to, int weight = 1) {
        adjacency[static_cast<std::size_t>(from)].emplace_back(to, weight);
        adjacency[static_cast<std::size_t>(to)].emplace_back(from, weight);
    }

    // Breadth-first search: visits vertices level by level.
    std::vector<int> bfs(int start) const {
        std::vector<bool> visited(adjacency.size(), false);
        std::vector<int> order;
        std::queue<int> pending;
        visited[static_cast<std::size_t>(start)] = true;
        pending.push(start);
        while (!pending.empty()) {
            int vertex = pending.front();
            pending.pop();
            order.push_back(vertex);
            for (const auto& edge :
                 adjacency[static_cast<std::size_t>(vertex)]) {
                if (!visited[static_cast<std::size_t>(edge.first)]) {
                    visited[static_cast<std::size_t>(edge.first)] = true;
                    pending.push(edge.first);
                }
            }
        }
        return order;
    }

    // Depth-first search: follows one path as far as it goes.
    std::vector<int> dfs(int start) const {
        std::vector<bool> visited(adjacency.size(), false);
        std::vector<int> order;
        dfsVisit(start, visited, order);
        return order;
    }

    // Dijkstra: shortest distances from `start` to every vertex.
    // Unreachable vertices keep distance = infinity.
    std::vector<int> dijkstra(int start) const {
        const int INF = std::numeric_limits<int>::max();
        std::vector<int> distance(adjacency.size(), INF);
        distance[static_cast<std::size_t>(start)] = 0;

        using Node = std::pair<int, int>;  // (distance, vertex)
        std::priority_queue<Node, std::vector<Node>, std::greater<Node>>
            pending;
        pending.emplace(0, start);

        while (!pending.empty()) {
            auto [dist, vertex] = pending.top();
            pending.pop();
            if (dist > distance[static_cast<std::size_t>(vertex)]) continue;
            for (const auto& edge :
                 adjacency[static_cast<std::size_t>(vertex)]) {
                int next = dist + edge.second;
                if (next < distance[static_cast<std::size_t>(edge.first)]) {
                    distance[static_cast<std::size_t>(edge.first)] = next;
                    pending.emplace(next, edge.first);
                }
            }
        }
        return distance;
    }
};
