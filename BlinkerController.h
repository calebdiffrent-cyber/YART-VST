#pragma once
#include <JuceHeader.h>

class BlinkerController
{
public:
    enum class State { idle, holding, removing, smoking };
    void trigger(float durationMs);
    void update(float deltaSeconds);
    State getState() const { return state; }
    float getProgress() const { return progress; }
    bool isActive() const { return state != State::idle; }
private:
    State state = State::idle;
    float holdSeconds = 1.8f;
    float elapsed = 0.0f;
    float progress = 0.0f;
};
