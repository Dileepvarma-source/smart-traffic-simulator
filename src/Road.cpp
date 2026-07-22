#include "Road.h"

Road::Road(int fromId, int toId, double lengthKm, double speedLimitKmh)
    : fromId_(fromId), toId_(toId), lengthKm_(lengthKm), speedLimitKmh_(speedLimitKmh) {}

int Road::getFromId() const { return fromId_; }
int Road::getToId() const { return toId_; }
double Road::getLengthKm() const { return lengthKm_; }
double Road::getSpeedLimitKmh() const { return speedLimitKmh_; }

double Road::getCongestionFactor() const { return congestionFactor_; }

void Road::setCongestionFactor(double factor) {
    // TODO: Consider clamping/validating factor (e.g. factor >= 1.0)
    // once real congestion inputs are wired in.
    congestionFactor_ = factor;
}

double Road::getTravelTime() const {
    if (speedLimitKmh_ <= 0.0) {
        return lengthKm_; // Avoid divide-by-zero; TODO: handle more gracefully.
    }
    return (lengthKm_ / speedLimitKmh_) * congestionFactor_;
}
