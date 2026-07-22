#pragma once

#include <vector>
#include <memory>
#include "Graph.h"
#include "Vehicle.h"

/**
 * Simulator ties everything together: it owns the Graph and a list of
 * active Vehicles, and advances the whole system one tick at a time.
 * Each tick:
 *   1. Traffic signals are advanced.
 *   2. Vehicles are moved along their precomputed routes.
 *   3. (TODO) Congestion is recalculated based on vehicle density.
 */
class Simulator {
public:
    explicit Simulator(Graph& graph);

    // Spawns a vehicle at sourceId heading to destinationId, computing its
    // route with the given algorithm ("dijkstra" or "astar"). Returns the
    // new vehicle's id, or -1 if no route could be found.
    int spawnVehicle(int sourceId, int destinationId, const std::string& algorithm = "astar");

    // Advances the entire simulation by one tick.
    void tick();

    // Runs the simulation for a fixed number of ticks, printing state
    // to stdout as it goes (see printStatus()).
    void run(int numTicks);

    bool allVehiclesArrived() const;

    // TODO: Add getters for simulation metrics (average travel time,
    // per-road congestion history, per-intersection queue history) once
    // those are tracked, so main.cpp / a reporting layer can consume them.

private:
    void tickSignals();
    void tickVehicles();
    void updateCongestion(); // TODO: implement using live vehicle density
    void printStatus(int tickNumber) const;

    Graph& graph_;
    std::vector<Vehicle> vehicles_;
    int nextVehicleId_ = 1;
};
