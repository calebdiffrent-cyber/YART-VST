#include "SmokeParticles.h"

void SmokeParticles::emit(juce::Point<float> origin)
{
    for (int i = 0; i < 3; ++i)
    {
        Particle p;
        p.pos = origin;
        p.vel = { random.nextFloat() * 18.0f - 9.0f, -18.0f - random.nextFloat() * 24.0f };
        p.radius = 5.0f + random.nextFloat() * 10.0f;
        p.life = 1.4f + random.nextFloat() * 1.0f;
        particles.add(p);
    }
}

void SmokeParticles::update(float dt)
{
    for (int i = particles.size(); --i >= 0;)
    {
        auto& p = particles.getReference(i);
        p.age += dt;
        p.pos += p.vel * dt;
        p.vel.x += std::sin(p.age * 3.0f) * 5.0f * dt;
        p.radius += 3.5f * dt;
        if (p.age >= p.life) particles.remove(i);
    }
}

void SmokeParticles::draw(juce::Graphics& g) const
{
    for (const auto& p : particles)
    {
        const float alpha = juce::jlimit(0.0f, 0.38f, (1.0f - p.age / p.life) * 0.32f);
        g.setColour(juce::Colours::lightgrey.withAlpha(alpha));
        g.fillEllipse(p.pos.x - p.radius, p.pos.y - p.radius, p.radius * 2.0f, p.radius * 2.0f);
    }
}
