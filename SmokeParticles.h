#pragma once
#include <JuceHeader.h>

class SmokeParticles
{
public:
    void emit(juce::Point<float> origin);
    void update(float dt);
    void draw(juce::Graphics& g) const;
private:
    struct Particle { juce::Point<float> pos, vel; float radius = 8.0f, life = 1.0f, age = 0.0f; };
    juce::Array<Particle> particles;
    juce::Random random;
    float emission = 0.0f;
};
