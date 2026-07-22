#include "Pathfinder.h"

#include <queue>
#include <unordered_map>
#include <unordered_set>
#include <cmath>
#include <algorithm>

double Pathfinder::heuristic(const Graph& graph, int fromId, int toId) {
    auto from = graph.getIntersection(fromId);
    auto to = graph.getIntersection(toId);
    if (!from || !to) {
        return 0.0;
    }
    double dx = from->getX() - to->getX();
    double dy = from->getY() - to->getY();
    // TODO: Divide by an assumed max speed to convert distance -> time
    // units, so this heuristic is admissible (never overestimates).
    return std::sqrt(dx * dx + dy * dy);
}

PathResult Pathfinder::search(const Graph& graph, int sourceId, int destinationId,
                               bool useHeuristic) {
    PathResult result;

    // priorityKey = costSoFar (+ heuristic if enabled)
    using QueueEntry = std::pair<double, int>; // (priority, intersectionId)
    std::priority_queue<QueueEntry, std::vector<QueueEntry>, std::greater<>> openSet;

    std::unordered_map<int, double> costSoFar;
    std::unordered_map<int, int> cameFrom;
    std::unordered_set<int> visited;

    costSoFar[sourceId] = 0.0;
    double startPriority = useHeuristic ? heuristic(graph, sourceId, destinationId) : 0.0;
    openSet.push({startPriority, sourceId});

    while (!openSet.empty()) {
        auto [priority, current] = openSet.top();
        openSet.pop();

        if (visited.count(current)) {
            continue; // Already finalized this node with a better cost.
        }
        visited.insert(current);

        if (current == destinationId) {
            break; // Shortest path to destination found.
        }

        for (const Road& road : graph.getOutgoingRoads(current)) {
            int neighbor = road.getToId();
            if (visited.count(neighbor)) {
                continue;
            }

            double newCost = costSoFar[current] + road.getTravelTime();

            auto it = costSoFar.find(neighbor);
            if (it == costSoFar.end() || newCost < it->second) {
                costSoFar[neighbor] = newCost;
                cameFrom[neighbor] = current;

                double newPriority = newCost;
                if (useHeuristic) {
                    newPriority += heuristic(graph, neighbor, destinationId);
                }
                openSet.push({newPriority, neighbor});
            }
        }

        // TODO: Early-exit optimizations, tie-breaking rules, and
        // bidirectional search are common extensions once the basic
        // algorithm is verified to work correctly.
    }

    auto costIt = costSoFar.find(destinationId);
    if (costIt == costSoFar.end()) {
        result.found = false;
        return result; // No path exists.
    }

    // Reconstruct path by walking cameFrom back from destination to source.
    std::vector<int> path;
    int node = destinationId;
    path.push_back(node);
    while (node != sourceId) {
        auto prevIt = cameFrom.find(node);
        if (prevIt == cameFrom.end()) {
            // Should not happen if costSoFar has an entry, but guard anyway.
            result.found = false;
            return result;
        }
        node = prevIt->second;
        path.push_back(node);
    }
    std::reverse(path.begin(), path.end());

    result.path = std::move(path);
    result.totalCost = costIt->second;
    result.found = true;
    return result;
}

PathResult Pathfinder::dijkstra(const Graph& graph, int sourceId, int destinationId) {
    return search(graph, sourceId, destinationId, /*useHeuristic=*/false);
}

PathResult Pathfinder::aStar(const Graph& graph, int sourceId, int destinationId) {
    return search(graph, sourceId, destinationId, /*useHeuristic=*/true);
}
