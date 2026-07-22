#include "Simulator.h"
#include "Pathfinder.h"
#include "TrafficSignal.h"

#include <iostream>

Simulator::Simulator(Graph& graph) : graph_(graph) {}

int Simulator::spawnVehicle(int sourceId, int destinationId, const std::string& algorithm) {
    PathResult result = (algorithm == "dijkstra")
        ? Pathfinder::dijkstra(graph_, sourceId, destinationId)
        : Pathfinder::aStar(graph_, sourceId, destinationId);

    if (!result.found) {
        std::cerr << "No route found from " << sourceId << " to " << destinationId << "\n";
        return -1;
    }

    Vehicle vehicle(nextVehicleId_++, sourceId, destinationId);
    vehicle.setRoute(result.path);
    vehicles_.push_back(vehicle);

    std::cout << "Spawned vehicle " << vehicle.getId()
              << " (" << sourceId << " -> " << destinationId << "), "
              << "estimated travel time: " << result.totalCost << " units\n";

    return vehicle.getId();
}

void Simulator::tickSignals() {
    for (auto& [id, intersection] : graph_.getAllIntersections()) {
        auto signal = intersection->getTrafficSignal();
        if (signal) {
            signal->tick();
        }
    }
}

void Simulator::tickVehicles() {
    for (auto& vehicle : vehicles_) {
        if (!vehicle.hasArrived()) {
            // TODO: Before calling advance(), check whether the vehicle's
            // next intersection has a RED signal and, if so, keep it
            // waiting (also increment Intersection::incrementQueue()).
            vehicle.advance();
        }
    }
}

void Simulator::updateCongestion() {
    // TODO: For each Road in the graph, count how many vehicles are
    // currently traversing it (based on each Vehicle's current route
    // segment) and set Road::setCongestionFactor() proportionally,
    // e.g. congestion = 1 + (vehicleCount / roadCapacity).
    //
    // After updating congestion, you may want to periodically
    // re-run Pathfinder for vehicles still en route so they can react
    // to new traffic conditions (dynamic rerouting).
}

void Simulator::printStatus(int tickNumber) const {
    std::cout << "--- Tick " << tickNumber << " ---\n";
    for (const auto& vehicle : vehicles_) {
        const auto& route = vehicle.getRoute();
        int idx = vehicle.getCurrentRouteIndex();
        int currentIntersection = route.empty() ? -1 : route[idx];
        std::cout << "  Vehicle " << vehicle.getId()
                  << " at intersection " << currentIntersection
                  << (vehicle.hasArrived() ? " [ARRIVED]" : "")
                  << "\n";
    }

    // TODO: Also print signal states per intersection, and any congestion
    // metrics once updateCongestion() is implemented.
}

void Simulator::tick() {
    tickSignals();
    tickVehicles();
    updateCongestion();
}

bool Simulator::allVehiclesArrived() const {
    for (const auto& vehicle : vehicles_) {
        if (!vehicle.hasArrived()) {
            return false;
        }
    }
    return !vehicles_.empty();
}

void Simulator::run(int numTicks) {
    for (int t = 1; t <= numTicks; ++t) {
        tick();
        printStatus(t);

        if (allVehiclesArrived()) {
            std::cout << "All vehicles have arrived at their destinations.\n";
            break;
        }
    }

    // TODO: Print a final summary report here: total ticks used,
    // per-vehicle travel time, average travel time across all vehicles.
}
