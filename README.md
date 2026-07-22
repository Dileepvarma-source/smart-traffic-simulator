# Smart Traffic Simulator

A C++ traffic simulation system that models a road network as a weighted
graph and simulates vehicle routing using **Dijkstra's algorithm** and
**A\* search**. The project is organized with clean, modular
object-oriented components (`Road`, `Intersection`, `TrafficSignal`,
`Vehicle`, `Graph`) so it can be extended into a full scale simulator.

## Tech Stack
- C++17
- STL (vector, unordered_map, priority_queue, etc.)
- CMake build system
- Object-Oriented Design (SOLID-ish, modular headers/sources)

## Project Structure

```
SmartTrafficSimulator/
├── CMakeLists.txt
├── README.md
├── include/
│   ├── Intersection.h      # Graph node: an intersection/junction
│   ├── Road.h              # Graph edge: a road segment between two intersections
│   ├── TrafficSignal.h     # Traffic light state machine at an intersection
│   ├── Vehicle.h           # A vehicle traveling through the network
│   ├── Graph.h             # The road network (adjacency list of Roads)
│   ├── Pathfinder.h        # Dijkstra + A* shortest path implementations
│   └── Simulator.h         # Ticks the whole simulation forward in time
└── src/
    ├── Intersection.cpp
    ├── Road.cpp
    ├── TrafficSignal.cpp
    ├── Vehicle.cpp
    ├── Graph.cpp
    ├── Pathfinder.cpp
    ├── Simulator.cpp
    └── main.cpp             # Builds a sample network and runs the simulation
```

## How It Works (current skeleton)

1. `Graph` stores `Intersection` nodes (each with 2D coordinates for the A*
   heuristic) and `Road` edges (each with length, speed limit, and a
   congestion factor that scales travel time).
2. `Pathfinder` runs **Dijkstra** (uniform-cost search over travel time) and
   **A\*** (Dijkstra + straight-line-distance heuristic) to compute shortest
   routes between two intersections.
3. `TrafficSignal` is a simple state machine (RED → GREEN → YELLOW → RED)
   attached to each `Intersection`.
4. `Vehicle` objects are spawned with a source/destination, get a route from
   `Pathfinder`, and are advanced by `Simulator` on every tick.
5. `Simulator` is the main loop: it advances signals, moves vehicles along
   their routes, and (as a TODO) should update congestion based on vehicle
   density so routes can be recomputed dynamically.

## Build & Run

```bash
mkdir build && cd build
cmake ..
cmake --build .
./SmartTrafficSimulator
```

## Roadmap / TODO (high level)

This is intentionally a **working skeleton**, not a finished product, so
you can build it out yourself and describe the design decisions in
interviews/reports. Each file has inline `// TODO:` comments. The big
themes across the project are:

- [ ] **Dynamic congestion**: update `Road` congestion factors from live
      vehicle density and re-run pathfinding to reroute vehicles (this is
      the "smart" part of "smart traffic simulator").
- [ ] **Adaptive traffic signals**: change signal timing based on queue
      length at each `Intersection` instead of a fixed cycle.
- [ ] **Vehicle behavior**: acceleration/deceleration, stopping at RED
      signals, queuing behind other vehicles, collision avoidance.
- [ ] **Network loading**: load road networks from a JSON/CSV file instead
      of hardcoding them in `main.cpp`.
- [ ] **Visualization**: either a simple ASCII/console renderer per tick,
      or export simulation state per tick to a file that a Python/JS script
      can animate.
- [ ] **Metrics/reporting**: average travel time, total congestion,
      throughput per intersection, exported as CSV.
- [ ] **Unit tests**: add a `tests/` directory (e.g. with Catch2 or GoogleTest)
      for `Graph`, `Pathfinder`, and `TrafficSignal`.
- [ ] **Multi-threading** (stretch goal): simulate multiple regions of the
      network in parallel.

## Suggested Resume Bullet (once extended)

> Developed a smart traffic simulation system in C++, modeling road
> networks as weighted graphs and implementing Dijkstra's and A* algorithms
> for dynamic shortest-path routing; designed modular OOP components for
> roads, intersections, traffic signals, and vehicles, enabling a scalable
> and extensible simulation architecture.
