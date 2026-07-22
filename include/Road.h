#pragma once

/**
 * Road represents a directed edge in the road network graph, connecting
 * a "from" intersection to a "to" intersection. It carries the physical
 * length, a speed limit, and a congestion factor that together determine
 * the effective travel time (the edge weight used by Dijkstra/A*).
 */
class Road {
public:
    Road(int fromId, int toId, double lengthKm, double speedLimitKmh);

    int getFromId() const;
    int getToId() const;
    double getLengthKm() const;
    double getSpeedLimitKmh() const;

    // Congestion factor: 1.0 = free flow, >1.0 = slower due to traffic.
    double getCongestionFactor() const;
    void setCongestionFactor(double factor);

    // Effective travel time in "time units" for this road right now,
    // used as the edge weight for Dijkstra/A*.
    // time = (length / speedLimit) * congestionFactor
    double getTravelTime() const;

    // TODO: Instead of a manually-set congestion factor, compute this
    // dynamically in Simulator based on how many Vehicles are currently
    // on this Road (e.g. congestionFactor = 1 + currentVehicleCount / capacity).
    // That is what makes routing "smart"/adaptive rather than static.

private:
    int fromId_;
    int toId_;
    double lengthKm_;
    double speedLimitKmh_;
    double congestionFactor_ = 1.0;
};
