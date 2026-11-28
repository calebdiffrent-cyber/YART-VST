#include "BlinkerController.h"

void BlinkerController::trigger(float durationMs)
{
    if (state != State::idle) return;
    holdSeconds = juce::jlimit(0.25f, 6.0f, durationMs / 1000.0f);
    elapsed = progress = 0.0f;
    state = State::holding;
}

void BlinkerController::update(float dt)
{
    dt = juce::jlimit(0.0f, 0.05f, dt);
    elapsed += dt;
    if (state == State::holding)
    {
        progress = juce::jlimit(0.0f, 1.0f, elapsed / holdSeconds);
        if (elapsed >= holdSeconds) { state = State::removing; elapsed = 0.0f; }
    }
    else if (state == State::removing && elapsed >= 0.28f)
    {
        state = State::smoking; elapsed = 0.0f;
    }
    else if (state == State::smoking && elapsed >= 2.4f)
    {
        state = State::idle; elapsed = 0.0f; progress = 0.0f;
    }
}
