#pragma once

#include <vector>
#include <limits>
#include "Graph.h"

/**
 * PathResult bundles the output of a shortest-path search: the ordered
 * list of intersection ids from source to destination (empty if no path
 * exists), and the total cost (travel time) of that path.
 */
struct PathResult {
    std::vector<int> path;
    double totalCost = std::numeric_limits<double>::infinity();
    bool found = false;
};

/**
 * Pathfinder provides static shortest-path routines over a Graph, using
 * Road::getTravelTime() as the edge weight. This is where the "route
 * optimization" part of the project lives.
 */
class Pathfinder {
public:
    // Classic Dijkstra's algorithm: explores nodes in order of increasing
    // cumulative cost, guaranteeing the shortest path in a graph with
    // non-negative edge weights (travel times are always >= 0 here).
    static PathResult dijkstra(const Graph& graph, int sourceId, int destinationId);

    // A* search: like Dijkstra, but guided by a heuristic estimate of the
    // remaining distance to the destination, which usually explores fewer
    // nodes when the heuristic is good.
    static PathResult aStar(const Graph& graph, int sourceId, int destinationId);

    // TODO: Add a version of these that accepts a "max detour" or
    // "avoid intersection ids" parameter, useful for simulating road
    // closures or vehicle-specific constraints (e.g. no trucks on
    // certain roads).

    // TODO: Add caching/memoization if the same source/destination pairs
    // are queried repeatedly and the graph hasn't changed since the last
    // computation (invalidate the cache whenever congestion is updated).

private:
    // Straight-line (Euclidean) distance heuristic for A*, using
    // Intersection coordinates. This assumes travel time scales roughly
    // with physical distance, which is an approximation.
    //
    // TODO: A more realistic heuristic would divide straight-line distance
    // by the maximum speed limit in the network, so the heuristic never
    // overestimates the true travel time (required for A* to remain optimal).
    static double heuristic(const Graph& graph, int fromId, int toId);

    // Shared implementation for both dijkstra() and aStar(); useHeuristic
    // toggles whether the heuristic() function contributes to the priority.
    static PathResult search(const Graph& graph, int sourceId, int destinationId,
                              bool useHeuristic);
};
