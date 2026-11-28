#pragma once
#include <JuceHeader.h>
#include "BlinkerController.h"
#include "SmokeParticles.h"

class CharacterAnimation
{
public:
    void update(float dt, BlinkerController::State state);
    void draw(juce::Graphics& g, juce::Rectangle<float> bounds) const;
private:
    SmokeParticles smoke;
    float time = 0.0f;
    float armBlend = 0.0f;
    float smokeClock = 0.0f;
};
