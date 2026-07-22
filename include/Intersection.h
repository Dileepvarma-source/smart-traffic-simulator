#pragma once

#include <string>
#include <memory>

class TrafficSignal;

/**
 * Intersection represents a node in the road network graph.
 * It has an id, a human-readable name, 2D coordinates (used by the
 * A* heuristic), and an optional TrafficSignal controlling traffic
 * flow through it.
 */
class Intersection {
public:
    Intersection(int id, std::string name, double x, double y);

    int getId() const;
    const std::string& getName() const;
    double getX() const;
    double getY() const;

    // Attach/access a traffic signal for this intersection.
    void setTrafficSignal(std::shared_ptr<TrafficSignal> signal);
    std::shared_ptr<TrafficSignal> getTrafficSignal() const;

    // TODO: Track number of vehicles currently queued/waiting at this
    // intersection. This is needed for:
    //   1. Adaptive traffic signal timing (longer queue -> longer green).
    //   2. Reporting/metrics (average wait time per intersection).
    int getQueueLength() const { return queueLength_; }
    void incrementQueue() { ++queueLength_; }
    void decrementQueue() { if (queueLength_ > 0) --queueLength_; }

private:
    int id_;
    std::string name_;
    double x_;
    double y_;
    std::shared_ptr<TrafficSignal> signal_;
    int queueLength_ = 0;
};
