#include "Graph.h"

const std::vector<Road> Graph::emptyRoads_;

bool Graph::addIntersection(std::shared_ptr<Intersection> intersection) {
    int id = intersection->getId();
    if (intersections_.find(id) != intersections_.end()) {
        return false; // already exists
    }
    intersections_[id] = std::move(intersection);
    adjacency_[id]; // ensure an entry exists even with no roads yet
    return true;
}

void Graph::addRoad(int fromId, int toId, double lengthKm, double speedLimitKmh,
                     bool bidirectional) {
    adjacency_[fromId].emplace_back(fromId, toId, lengthKm, speedLimitKmh);

    if (bidirectional) {
        adjacency_[toId].emplace_back(toId, fromId, lengthKm, speedLimitKmh);
    }

    // TODO: Validate that fromId/toId actually exist in intersections_
    // and handle the error case (throw, log, or return a bool) instead
    // of silently creating adjacency entries for unknown ids.
}

std::shared_ptr<Intersection> Graph::getIntersection(int id) const {
    auto it = intersections_.find(id);
    return it != intersections_.end() ? it->second : nullptr;
}

const std::unordered_map<int, std::shared_ptr<Intersection>>& Graph::getAllIntersections() const {
    return intersections_;
}

const std::vector<Road>& Graph::getOutgoingRoads(int fromId) const {
    auto it = adjacency_.find(fromId);
    return it != adjacency_.end() ? it->second : emptyRoads_;
}
