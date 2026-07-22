#include "Intersection.h"
#include "TrafficSignal.h"

Intersection::Intersection(int id, std::string name, double x, double y)
    : id_(id), name_(std::move(name)), x_(x), y_(y) {}

int Intersection::getId() const { return id_; }

const std::string& Intersection::getName() const { return name_; }

double Intersection::getX() const { return x_; }

double Intersection::getY() const { return y_; }

void Intersection::setTrafficSignal(std::shared_ptr<TrafficSignal> signal) {
    signal_ = std::move(signal);
}

std::shared_ptr<TrafficSignal> Intersection::getTrafficSignal() const {
    return signal_;
}

// TODO: Add logic here (or in Simulator) that uses queueLength_ to
// dynamically adjust how long this intersection's TrafficSignal stays
// green, e.g. signal_->extendGreen() when queueLength_ crosses a threshold.
