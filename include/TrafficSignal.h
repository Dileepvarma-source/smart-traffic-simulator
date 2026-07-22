#pragma once

/**
 * TrafficSignal models a traffic light as a simple state machine:
 *   RED -> GREEN -> YELLOW -> RED -> ...
 *
 * Each state has a fixed duration (in simulation ticks). Call tick()
 * once per simulation step to advance the internal timer/state.
 */
class TrafficSignal {
public:
    enum class State { RED, GREEN, YELLOW };

    TrafficSignal(int redDuration = 10, int greenDuration = 8, int yellowDuration = 3);

    // Advance the signal by one simulation tick.
    void tick();

    State getState() const;
    bool isGreen() const;

    // TODO: Add adaptive timing support, e.g.:
    //   void extendGreen(int extraTicks);
    // so the Simulator/Intersection can lengthen the green phase when
    // a queue is building up, instead of using fixed durations.

    // TODO: Add a method to synchronize signals across intersections
    // ("green wave") for a more realistic traffic flow simulation.

private:
    State state_ = State::RED;
    int timer_ = 0;

    int redDuration_;
    int greenDuration_;
    int yellowDuration_;
};
