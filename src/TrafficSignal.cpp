#include "TrafficSignal.h"

TrafficSignal::TrafficSignal(int redDuration, int greenDuration, int yellowDuration)
    : redDuration_(redDuration),
      greenDuration_(greenDuration),
      yellowDuration_(yellowDuration) {}

void TrafficSignal::tick() {
    ++timer_;

    switch (state_) {
        case State::RED:
            if (timer_ >= redDuration_) {
                state_ = State::GREEN;
                timer_ = 0;
            }
            break;
        case State::GREEN:
            if (timer_ >= greenDuration_) {
                state_ = State::YELLOW;
                timer_ = 0;
            }
            break;
        case State::YELLOW:
            if (timer_ >= yellowDuration_) {
                state_ = State::RED;
                timer_ = 0;
            }
            break;
    }

    // TODO: Replace this fixed-cycle logic with adaptive timing driven by
    // the owning Intersection's queue length (see Intersection::getQueueLength()).
}

TrafficSignal::State TrafficSignal::getState() const { return state_; }

bool TrafficSignal::isGreen() const { return state_ == State::GREEN; }
