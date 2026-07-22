#include "Vehicle.h"

Vehicle::Vehicle(int id, int sourceId, int destinationId)
    : id_(id), sourceId_(sourceId), destinationId_(destinationId) {}

int Vehicle::getId() const { return id_; }
int Vehicle::getSourceId() const { return sourceId_; }
int Vehicle::getDestinationId() const { return destinationId_; }

void Vehicle::setRoute(const std::vector<int>& route) {
    route_ = route;
    currentIndex_ = 0;
    arrived_ = route_.empty();
}

const std::vector<int>& Vehicle::getRoute() const { return route_; }

int Vehicle::getCurrentRouteIndex() const { return currentIndex_; }

bool Vehicle::advance() {
    if (arrived_ || route_.empty()) {
        arrived_ = true;
        return true;
    }

    // TODO: Before advancing, check the TrafficSignal state at the next
    // intersection (route_[currentIndex_ + 1]) and hold position if it's
    // RED. This requires giving Vehicle access to the Graph/Simulator,
    // or having Simulator perform this check before calling advance().

    if (currentIndex_ + 1 < static_cast<int>(route_.size())) {
        ++currentIndex_;
    }

    if (currentIndex_ == static_cast<int>(route_.size()) - 1) {
        arrived_ = true;
    }

    return arrived_;
}

bool Vehicle::hasArrived() const { return arrived_; }
