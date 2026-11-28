#include "CharacterAnimation.h"

void CharacterAnimation::update(float dt, BlinkerController::State state)
{
    time += dt;
    const float target = state == BlinkerController::State::holding ? 1.0f : 0.0f;
    armBlend += (target - armBlend) * juce::jlimit(0.0f, 1.0f, dt * 8.0f);
    if (state == BlinkerController::State::smoking)
    {
        smokeClock += dt;
        if (smokeClock > 0.075f) { smoke.emit({ 0.0f, 0.0f }); smokeClock = 0.0f; }
    }
    else smokeClock = 0.0f;
    smoke.update(dt);
}

void CharacterAnimation::draw(juce::Graphics& g, juce::Rectangle<float> b) const
{
    const float cx = b.getCentreX();
    const float headY = b.getY() + b.getHeight() * 0.22f + std::sin(time * 2.0f) * 2.0f;
    const float scale = juce::jmin(b.getWidth(), b.getHeight()) / 210.0f;
    auto pt = [=](float x, float y) { return juce::Point<float>(cx + x * scale, headY + y * scale); };
    g.setColour(juce::Colour(0xffe8e0d2));
    g.setColour(juce::Colour(0xffeee8dc));
    g.drawEllipse(cx - 25*scale, headY - 28*scale, 50*scale, 50*scale, 3.0f*scale);
    g.drawLine( cx-9*scale, headY-5*scale, cx-5*scale, headY-5*scale, 2.2f*scale);
    g.drawLine( cx+6*scale, headY-5*scale, cx+10*scale, headY-5*scale, 2.2f*scale);
    g.drawArc(cx-9*scale, headY+2*scale, 18*scale, 10*scale, 0.2f, 2.8f, 2.0f*scale);

    const auto shoulder = pt(0, 30), hip = pt(0, 112);
    g.drawLine(shoulder.x, shoulder.y, hip.x, hip.y, 4.0f*scale);
    g.drawLine(hip.x, hip.y, pt(-25, 166).x, pt(-25, 166).y, 4.0f*scale);
    g.drawLine(hip.x, hip.y, pt(28, 165).x, pt(28, 165).y, 4.0f*scale);

    const auto leftHand = pt(-38, 90);
    const auto rightShoulder = pt(0, 45);
    const auto hand = pt(35.0f * armBlend + 42.0f * (1.0f-armBlend), 42.0f - 32.0f * armBlend);
    g.drawLine(rightShoulder.x, rightShoulder.y, hand.x, hand.y, 4.0f*scale);
    g.drawLine(shoulder.x, shoulder.y, leftHand.x, leftHand.y, 4.0f*scale);

    // Small hand-drawn YART prop held near the mouth while the blinker is active.
    if (armBlend > 0.12f)
    {
        g.setColour(juce::Colour(0xffd6d0c5));
        g.drawLine(hand.x, hand.y, hand.x + 17*scale, hand.y - 2*scale, 5.0f*scale);
        g.setColour(juce::Colour(0xffd45a46));
        g.drawLine(hand.x + 5*scale, hand.y - 2*scale, hand.x + 14*scale, hand.y - 2*scale, 5.0f*scale);
    }

    // Smoke particles are drawn in editor coordinates via the mouth anchor.
    g.saveState();
    g.addTransform(juce::AffineTransform::translation(cx, headY + 10*scale));
    smoke.draw(g);
    g.restoreState();
}
