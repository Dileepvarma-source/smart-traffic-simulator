#pragma once

#include <vector>
#include <string>

/**
 * Vehicle represents a single vehicle traveling from a source intersection
 * to a destination intersection along a precomputed route (a sequence of
 * intersection ids produced by Pathfinder).
 */
class Vehicle {
public:
    Vehicle(int id, int sourceId, int destinationId);

    int getId() const;
    int getSourceId() const;
    int getDestinationId() const;

    // The route is a list of intersection ids from source to destination,
    // typically produced by Pathfinder::dijkstra or Pathfinder::aStar.
    void setRoute(const std::vector<int>& route);
    const std::vector<int>& getRoute() const;

    // Index into the route representing the vehicle's current position.
    int getCurrentRouteIndex() const;

    // Advance the vehicle one step along its route. Returns true if the
    // vehicle has reached its destination.
    bool advance();

    bool hasArrived() const;

    // TODO: Track elapsed simulation time / distance traveled so the
    // Simulator can report per-vehicle travel time at the end of a run.

    // TODO: Add speed/acceleration state and a notion of "waiting at a red
    // signal" so Vehicle::advance() can respect TrafficSignal state instead
    // of moving unconditionally every tick.

private:
    int id_;
    int sourceId_;
    int destinationId_;
    std::vector<int> route_;
    int currentIndex_ = 0;
    bool arrived_ = false;
};
