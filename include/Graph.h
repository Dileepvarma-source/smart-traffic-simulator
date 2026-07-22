#pragma once

#include <unordered_map>
#include <vector>
#include <memory>
#include "Intersection.h"
#include "Road.h"

/**
 * Graph owns all Intersections (nodes) and Roads (directed weighted edges)
 * that make up the road network. It exposes an adjacency-list view that
 * Pathfinder uses to run Dijkstra/A*.
 */
class Graph {
public:
    // Adds an intersection to the network. Returns false if the id already exists.
    bool addIntersection(std::shared_ptr<Intersection> intersection);

    // Adds a directed road from -> to. If bidirectional is true, also adds
    // the reverse road with the same length/speed limit.
    void addRoad(int fromId, int toId, double lengthKm, double speedLimitKmh,
                 bool bidirectional = true);

    std::shared_ptr<Intersection> getIntersection(int id) const;
    const std::unordered_map<int, std::shared_ptr<Intersection>>& getAllIntersections() const;

    // Returns all outgoing roads from a given intersection id.
    const std::vector<Road>& getOutgoingRoads(int fromId) const;

    // TODO: Add a removeRoad/removeIntersection for dynamic scenarios
    // (e.g. simulating road closures or accidents).

    // TODO: Add loadFromFile(const std::string& path) to build the graph
    // from an external JSON/CSV description instead of hardcoding it in
    // main.cpp. This would make the simulator usable for arbitrary cities.

private:
    std::unordered_map<int, std::shared_ptr<Intersection>> intersections_;
    std::unordered_map<int, std::vector<Road>> adjacency_;

    static const std::vector<Road> emptyRoads_;
};
