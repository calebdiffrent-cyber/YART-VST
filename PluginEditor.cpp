#include "PluginEditor.h"

namespace {
    const juce::Colour wall(0xff242321), mortar(0xff393632), chalk(0xffe7dfd0),
        orange(0xffd65d43), muted(0xffaaa398);
}

YARTAudioProcessorEditor::YARTAudioProcessorEditor(YARTAudioProcessor& p)
    : AudioProcessorEditor(&p), processor(p)
{
    setSize(920, 560);
    title.setText("YART", juce::dontSendNotification);
    title.setFont(juce::Font(juce::FontOptions(42.0f, juce::Font::bold)));
    title.setColour(juce::Label::textColourId, chalk);
    addAndMakeVisible(title);

    setupToggle(reverbButton, "REVERB");
    setupToggle(delayButton, "DELAY");
    setupToggle(distortionButton, "DISTORTION");
    setupToggle(chorusButton, "CHORUS");
    reverbAttach = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(p.parameters, "reverbOn", reverbButton);
    delayAttach = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(p.parameters, "delayOn", delayButton);
    distortionAttach = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(p.parameters, "distOn", distortionButton);
    chorusAttach = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(p.parameters, "chorusOn", chorusButton);
    for (auto* b : { &reverbButton, &delayButton, &distortionButton, &chorusButton })
        b->onClick = [this, b] { showPanel(b == &reverbButton ? 0 : b == &delayButton ? 1 : b == &distortionButton ? 2 : 3); };

    setupKnob(blinkerSlider, "BLINKER LENGTH");
    blinkerSlider.setRange(250, 6000, 10);
    blinkerSlider.setTextValueSuffix(" ms");
    blinkerAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "blinkerMs", blinkerSlider);
    setupKnob(mixSlider, "WET / DRY"); setupKnob(decaySlider, "DECAY"); setupKnob(roomSlider, "ROOM");
    setupKnob(delayTimeSlider, "TIME"); setupKnob(feedbackSlider, "FEEDBACK"); setupKnob(delayMixSlider, "MIX");
    setupKnob(driveSlider, "DRIVE"); setupKnob(distMixSlider, "MIX");
    setupKnob(chorusDepthSlider, "DEPTH"); setupKnob(chorusRateSlider, "RATE"); setupKnob(chorusMixSlider, "MIX");

    mixAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "reverbMix", mixSlider);
    decayAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "reverbDecay", decaySlider);
    roomAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "roomSize", roomSlider);
    delayTimeAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "delayTime", delayTimeSlider);
    feedbackAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "feedback", feedbackSlider);
    delayMixAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "delayMix", delayMixSlider);
    driveAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "distDrive", driveSlider);
    distMixAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "distMix", distMixSlider);
    chorusDepthAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "chorusDepth", chorusDepthSlider);
    chorusRateAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "chorusRate", chorusRateSlider);
    chorusMixAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "chorusMix", chorusMixSlider);

    for (auto* s : { &mixSlider, &decaySlider, &roomSlider, &delayTimeSlider, &feedbackSlider,
                     &delayMixSlider, &driveSlider, &distMixSlider, &chorusDepthSlider,
                     &chorusRateSlider, &chorusMixSlider })
        addAndMakeVisible(*s);

    hitButton.setClickingTogglesState(false);
    hitButton.setColour(juce::TextButton::buttonColourId, orange);
    hitButton.setColour(juce::TextButton::textColourOffId, juce::Colours::white);
    hitButton.onClick = [this] {
        if (!blinker.isActive())
            blinker.trigger(processor.parameters.getRawParameterValue("blinkerMs")->load());
    };
    addAndMakeVisible(hitButton);
    stateLabel.setColour(juce::Label::textColourId, orange);
    stateLabel.setFont(juce::Font(juce::FontOptions(12.0f, juce::Font::bold)));
    addAndMakeVisible(stateLabel);
    durationLabel.setColour(juce::Label::textColourId, chalk);
    addAndMakeVisible(durationLabel);
    panelLabel.setColour(juce::Label::textColourId, chalk);
    panelLabel.setFont(juce::Font(juce::FontOptions(15.0f, juce::Font::bold)));
    addAndMakeVisible(panelLabel);

    showPanel(0);
    lastTick = juce::Time::getMillisecondCounter();
    startTimerHz(30);
}

YARTAudioProcessorEditor::~YARTAudioProcessorEditor() = default;

void YARTAudioProcessorEditor::setupKnob(juce::Slider& s, const juce::String& name)
{
    s.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    s.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 72, 18);
    s.setName(name);
    s.setColour(juce::Slider::rotarySliderFillColourId, orange);
    s.setColour(juce::Slider::rotarySliderOutlineColourId, muted);
    s.setColour(juce::Slider::thumbColourId, chalk);
    s.setColour(juce::Slider::textBoxTextColourId, chalk);
    s.setColour(juce::Slider::textBoxOutlineColourId, juce::Colours::transparentBlack);
    addAndMakeVisible(s);
}

void YARTAudioProcessorEditor::setupToggle(juce::TextButton& b, const juce::String&)
{
    b.setClickingTogglesState(true);
    b.setColour(juce::TextButton::buttonColourId, juce::Colour(0xff45413b));
    b.setColour(juce::TextButton::buttonOnColourId, orange);
    b.setColour(juce::TextButton::textColourOffId, chalk);
    b.setColour(juce::TextButton::textColourOnId, juce::Colours::white);
    addAndMakeVisible(b);
}

void YARTAudioProcessorEditor::showPanel(int panel)
{
    activePanel = panel;
    panelLabel.setText(panel == 0 ? "REVERB / SPACE" : panel == 1 ? "DELAY / ECHO" :
                       panel == 2 ? "DISTORTION / DRIVE" : "CHORUS / MODULATION", juce::dontSendNotification);
    auto show = [panel](juce::Component& c, bool visible) { c.setVisible(visible); };
    for (auto* s : { &mixSlider, &decaySlider, &roomSlider }) show(*s, panel == 0);
    for (auto* s : { &delayTimeSlider, &feedbackSlider, &delayMixSlider }) show(*s, panel == 1);
    for (auto* s : { &driveSlider, &distMixSlider }) show(*s, panel == 2);
    for (auto* s : { &chorusDepthSlider, &chorusRateSlider, &chorusMixSlider }) show(*s, panel == 3);
    resized();
}


void YARTAudioProcessorEditor::paint(juce::Graphics& g)
{
    const auto w = (float)getWidth();
    const auto h = (float)getHeight();

    // Illustrated midnight alley: restrained navy/charcoal palette.
    g.fillAll(juce::Colour(0xff101522));
    juce::ColourGradient sky(juce::Colour(0xff171d2d), 0.0f, 0.0f,
                             juce::Colour(0xff080b12), 0.0f, h, false);
    g.setGradientFill(sky);
    g.fillRect(getLocalBounds());

    // Distant skyline and narrow alley opening.
    g.setColour(juce::Colour(0xff0b101b));
    g.fillRect(390.0f, 105.0f, 260.0f, 310.0f);
    g.fillRect(420.0f, 155.0f, 62.0f, 210.0f);
    g.fillRect(555.0f, 125.0f, 78.0f, 240.0f);
    g.setColour(juce::Colour(0xffb3a58a).withAlpha(0.55f));
    g.fillRect(437.0f, 205.0f, 13.0f, 20.0f);
    g.fillRect(574.0f, 185.0f, 14.0f, 22.0f);

    // Moon and overhead wires.
    g.setColour(juce::Colour(0xffc1c5d1).withAlpha(0.72f));
    g.fillEllipse(420.0f, 86.0f, 62.0f, 62.0f);
    g.setColour(juce::Colour(0xff8d96aa).withAlpha(0.18f));
    g.fillEllipse(433.0f, 98.0f, 12.0f, 9.0f);
    g.drawLine(0.0f, 115.0f, w, 80.0f, 1.2f);
    g.drawLine(0.0f, 145.0f, w, 112.0f, 1.0f);

    // Side walls converge toward the alley exit.
    g.setColour(juce::Colour(0xff242735));
    juce::Path leftWall;
    leftWall.startNewSubPath(0.0f, 42.0f);
    leftWall.lineTo(390.0f, 110.0f);
    leftWall.lineTo(390.0f, 455.0f);
    leftWall.lineTo(0.0f, 520.0f);
    leftWall.closeSubPath();
    g.fillPath(leftWall);

    g.setColour(juce::Colour(0xff202431));
    juce::Path rightWall;
    rightWall.startNewSubPath(w, 42.0f);
    rightWall.lineTo(650.0f, 110.0f);
    rightWall.lineTo(650.0f, 455.0f);
    rightWall.lineTo(w, 520.0f);
    rightWall.closeSubPath();
    g.fillPath(rightWall);

    // Subtle masonry seams on both walls.
    g.setColour(juce::Colour(0xff737887).withAlpha(0.16f));
    for (int y = 95; y < 510; y += 43)
    {
        g.drawLine(0.0f, (float)y, 390.0f, (float)(y + 18), 1.0f);
        g.drawLine(650.0f, (float)(y + 18), w, (float)y, 1.0f);
    }
    for (int x = 55; x < 385; x += 76)
        g.drawLine((float)x, 65.0f, (float)(x + 8), 490.0f, 1.0f);
    for (int x = 675; x < (int)w; x += 76)
        g.drawLine((float)x, 65.0f, (float)(x - 8), 490.0f, 1.0f);

    // Ground plane with perspective seams and small puddle reflections.
    g.setColour(juce::Colour(0xff090d15));
    juce::Path ground;
    ground.startNewSubPath(0.0f, 520.0f);
    ground.lineTo(w, 520.0f);
    ground.lineTo(w, h);
    ground.lineTo(0.0f, h);
    ground.closeSubPath();
    g.fillPath(ground);
    g.setColour(juce::Colour(0xff70798a).withAlpha(0.18f));
    g.drawLine(0.0f, 535.0f, 460.0f, 455.0f, 1.2f);
    g.drawLine(w, 535.0f, 630.0f, 455.0f, 1.2f);
    g.drawLine(150.0f, h, 460.0f, 455.0f, 1.0f);
    g.drawLine(790.0f, h, 630.0f, 455.0f, 1.0f);
    g.setColour(juce::Colour(0xff77869a).withAlpha(0.12f));
    g.fillEllipse(500.0f, 520.0f, 145.0f, 13.0f);
    g.fillEllipse(720.0f, 548.0f, 90.0f, 8.0f);

    // Chain-link gate in the distance.
    g.setColour(juce::Colour(0xff8b91a0).withAlpha(0.24f));
    g.drawRect(410.0f, 330.0f, 235.0f, 95.0f, 2.0f);
    for (int x = 410; x < 645; x += 18)
        g.drawLine((float)x, 330.0f, (float)(x + 95), 425.0f, 0.8f);
    for (int x = 410; x < 645; x += 18)
        g.drawLine((float)x, 425.0f, (float)(x + 95), 330.0f, 0.8f);

    // Warm streetlamp and restrained pool of light.
    g.setColour(juce::Colour(0xffe2c99c).withAlpha(0.09f));
    g.fillEllipse(700.0f, 115.0f, 180.0f, 170.0f);
    g.setColour(juce::Colour(0xffb6ad9d).withAlpha(0.7f));
    g.fillRoundedRectangle(805.0f, 54.0f, 5.0f, 100.0f, 2.0f);
    g.setColour(juce::Colour(0xffe4d1ad));
    g.fillEllipse(790.0f, 142.0f, 34.0f, 13.0f);

    // Dumpster silhouette on the far right.
    g.setColour(juce::Colour(0xff111722));
    g.fillRoundedRectangle(790.0f, 350.0f, 110.0f, 135.0f, 7.0f);
    g.setColour(juce::Colour(0xff566071).withAlpha(0.55f));
    g.drawRoundedRectangle(790.0f, 350.0f, 110.0f, 135.0f, 7.0f, 2.0f);
    g.drawLine(782.0f, 350.0f, 908.0f, 350.0f, 4.0f);
    g.setColour(juce::Colour(0xff8a8d99).withAlpha(0.28f));
    g.setFont(juce::Font(juce::FontOptions(13.0f, juce::Font::bold)));
    g.drawText("YART", 817, 405, 55, 20, juce::Justification::centred);

    // A few understated wall tags, kept behind the control panels.
    g.setColour(juce::Colour(0xffa6a9b3).withAlpha(0.24f));
    g.setFont(juce::Font(juce::FontOptions(24.0f, juce::Font::bold)));
    g.drawText("STAY UP", 18, 300, 170, 35, juce::Justification::centredLeft);
    g.drawText("NIGHT SHIFT", 700, 300, 175, 35, juce::Justification::centredRight);

    // Dark glass-like control zones preserve legibility without hiding the scene.
    g.setColour(juce::Colour(0xff080b12).withAlpha(0.84f));
    g.fillRoundedRectangle(18.0f, 86.0f, 330.0f, 420.0f, 12.0f);
    g.fillRoundedRectangle(365.0f, 86.0f, 535.0f, 420.0f, 12.0f);

    g.setColour(juce::Colour(0xffd0d3dc).withAlpha(0.85f));
    g.setFont(juce::Font(juce::FontOptions(13.0f, juce::Font::bold)));
    g.drawText("YART AUDIO  /  ALLEY SERIES", 30, 480, 260, 20, juce::Justification::centredLeft);

    // Character is drawn procedurally over the left-side alley panel.
    character.draw(g, { 55.0f, 120.0f, 255.0f, 310.0f });
}

void YARTAudioProcessorEditor::resized()
{
    title.setBounds(30, 14, 220, 58);
    reverbButton.setBounds(365, 22, 116, 42);
    delayButton.setBounds(490, 22, 105, 42);
    distortionButton.setBounds(604, 22, 132, 42);
    chorusButton.setBounds(745, 22, 105, 42);
    hitButton.setBounds(70, 425, 220, 42);
    stateLabel.setBounds(70, 390, 220, 22);
    durationLabel.setBounds(365, 380, 500, 22);
    panelLabel.setBounds(390, 110, 440, 30);

    blinkerSlider.setBounds(365, 410, 500, 74);
    auto place = [](juce::Slider& s, int x, int y) { s.setBounds(x, y, 112, 112); };
    if (activePanel == 0) { place(mixSlider, 405, 190); place(decaySlider, 560, 190); place(roomSlider, 715, 190); }
    if (activePanel == 1) { place(delayTimeSlider, 405, 190); place(feedbackSlider, 560, 190); place(delayMixSlider, 715, 190); }
    if (activePanel == 2) { place(driveSlider, 485, 190); place(distMixSlider, 655, 190); }
    if (activePanel == 3) { place(chorusDepthSlider, 405, 190); place(chorusRateSlider, 560, 190); place(chorusMixSlider, 715, 190); }
    blinkerSlider.setVisible(true);
    repaint();
}

void YARTAudioProcessorEditor::timerCallback()
{
    const auto now = juce::Time::getMillisecondCounter();
    const float dt = juce::jlimit(0.001f, 0.05f, (now - lastTick) / 1000.0f);
    lastTick = now;
    const auto oldState = blinker.getState();
    blinker.update(dt);
    character.update(dt, blinker.getState());
    const auto state = blinker.getState();
    const juce::String label = state == BlinkerController::State::idle ? "STATE: IDLE" :
        state == BlinkerController::State::holding ? "STATE: BLINKER" :
        state == BlinkerController::State::removing ? "STATE: PULLING AWAY" : "STATE: EXHALE";
    stateLabel.setText(label, juce::dontSendNotification);
    const float ms = processor.parameters.getRawParameterValue("blinkerMs")->load();
    durationLabel.setText("BLINKER LENGTH  •  " + juce::String(ms / 1000.0f, 2) + " SEC", juce::dontSendNotification);
    if (oldState != state || state != BlinkerController::State::idle) repaint();
}
