#include "PluginProcessor.h"
#include "PluginEditor.h"
#include <cmath>

StageCanvasComponent::StageCanvasComponent(AutoMixStageStudioAudioProcessor& p,
                                           uint64_t& selectedTrackIdRef,
                                           std::function<void()> onSelectionChanged)
    : processor(p),
      selectedTrackId(selectedTrackIdRef),
      selectionChangedCb(std::move(onSelectionChanged))
{
}

void StageCanvasComponent::paint(juce::Graphics& g)
{
    const auto bounds = getLocalBounds().toFloat();
    const float w = bounds.getWidth();
    const float h = bounds.getHeight();
    const float margin = 46.0f;

    g.setColour(juce::Colour(0xff020617));
    g.fillRoundedRectangle(bounds, 8.0f);
    g.setColour(juce::Colour(0xff1e293b));
    g.drawRoundedRectangle(bounds.reduced(0.5f), 8.0f, 1.0f);

    const float cx = w * 0.5f;
    const float cy = h - 22.0f;

    g.setColour(juce::Colour(0x2494a3b8));
    for (float r = 65.0f; r <= w * 0.52f; r += 65.0f)
    {
        juce::Path arc;
        arc.addCentredArc(cx, cy, r, r, 0.0f,
                          -juce::MathConstants<float>::halfPi,
                           juce::MathConstants<float>::halfPi, true);
        g.strokePath(arc, juce::PathStrokeType(1.0f));
    }

    const float dashes[] = { 4.0f, 4.0f };
    g.setColour(juce::Colour(0x3394a3b8));
    g.drawDashedLine(juce::Line<float>(cx, cy, cx, 20.0f), dashes, 2, 1.0f);
    g.drawDashedLine(juce::Line<float>(cx, cy, 28.0f, 36.0f), dashes, 2, 1.0f);
    g.drawDashedLine(juce::Line<float>(cx, cy, w - 28.0f, 36.0f), dashes, 2, 1.0f);

    g.setFont(10.0f);
    g.setColour(juce::Colour(0xff64748b));
    g.drawText("100% IZQ (L)", 12, (int)h - 24, 90, 14, juce::Justification::left);
    g.drawText("100% DER (R)", (int)w - 102, (int)h - 24, 90, 14, juce::Justification::right);
    g.drawText("FONDO / REVERB", (int)cx - 60, 6, 120, 14, juce::Justification::centred);

    g.setColour(juce::Colour(0xff38bdf8));
    g.fillEllipse(cx - 5.0f, cy - 5.0f, 10.0f, 10.0f);

    const auto snapshots = processor.getStageHub().getSnapshots();

    auto drawNode = [&](const StageTrackSnapshot& t, bool isSelected)
    {
        const float sx = cx + (t.pan / 100.0f) * (cx - margin);
        const float sy = (h - 54.0f) - (t.reverb / 85.0f) * (h - 92.0f);
        const auto& rule = getStageRule(t.genreIdx, t.roleIdx);
        const juce::Colour nodeCol = t.muted
            ? juce::Colour(0xff475569)
            : (t.colour.isTransparent() ? juce::Colour(rule.color) : t.colour);

        if (!t.muted && t.outPeak > 0.01f)
        {
            const float pr = (isSelected ? 16.0f : 12.0f) + juce::jmin(1.0f, t.outPeak) * 12.0f;
            g.setColour(nodeCol.withAlpha(0.24f));
            g.fillEllipse(sx - pr, sy - pr, pr * 2.0f, pr * 2.0f);
        }

        const float r = isSelected ? 15.0f : 11.5f;
        g.setColour(nodeCol);
        g.fillEllipse(sx - r, sy - r, r * 2.0f, r * 2.0f);

        if (isSelected)
        {
            g.setColour(juce::Colours::white);
            g.drawEllipse(sx - r, sy - r, r * 2.0f, r * 2.0f, 2.2f);
        }
        else if (t.id == processor.getInstanceId())
        {
            g.setColour(juce::Colour(0xff38bdf8));
            g.drawEllipse(sx - r, sy - r, r * 2.0f, r * 2.0f, 1.4f);
        }

        g.setFont(isSelected ? juce::Font(11.0f, juce::Font::bold) : juce::Font(10.0f));
        g.setColour(isSelected ? juce::Colours::white : juce::Colour(0xffcbd5e1));
        g.drawText(t.name.substring(0, 16), (int)sx - 55, (int)sy - (int)r - 15, 110, 14,
                   juce::Justification::centred, true);

        if (isSelected)
        {
            const int panInt = juce::roundToInt(t.pan);
            const juce::String panTag = (panInt == 0) ? "C"
                : (panInt < 0 ? "L" + juce::String(-panInt) + "%" : "R" + juce::String(panInt) + "%");
            g.setFont(9.5f);
            g.setColour(juce::Colour(0xff94a3b8));
            g.drawText(panTag + " · " + juce::String(t.gain, 1) + "dB",
                       (int)sx - 45, (int)sy + (int)r + 2, 90, 13, juce::Justification::centred);
        }
    };

    for (const auto& t : snapshots)
        if (t.id != selectedTrackId)
            drawNode(t, false);

    for (const auto& t : snapshots)
        if (t.id == selectedTrackId)
            drawNode(t, true);
}

void StageCanvasComponent::updateNodeFromMouse(juce::Point<float> pos)
{
    auto* targetApvts = processor.getStageHub().findApvts(selectedTrackId);
    if (targetApvts == nullptr)
        return;

    const float w = (float)getWidth();
    const float h = (float)getHeight();
    const float margin = 46.0f;

    const float normX = (pos.x - w * 0.5f) / (w * 0.5f - margin);
    const float nextPan = juce::jlimit(-100.0f, 100.0f, std::round(normX * 100.0f));

    const float normY = ((h - 54.0f) - pos.y) / (h - 92.0f);
    const float nextRev = juce::jlimit(0.0f, 85.0f, std::round(normY * 85.0f));

    if (auto* p = targetApvts->getParameter("pan"))
        p->setValueNotifyingHost(p->convertTo0to1(nextPan));
    if (auto* r = targetApvts->getParameter("reverb"))
        r->setValueNotifyingHost(r->convertTo0to1(nextRev));
}

void StageCanvasComponent::mouseDown(const juce::MouseEvent& e)
{
    const float w = (float)getWidth();
    const float h = (float)getHeight();
    const float margin = 46.0f;
    const float cx = w * 0.5f;

    const auto snapshots = processor.getStageHub().getSnapshots();
    uint64_t hitId = 0;
    float minDist = 26.0f;

    for (const auto& t : snapshots)
    {
        const float sx = cx + (t.pan / 100.0f) * (cx - margin);
        const float sy = (h - 54.0f) - (t.reverb / 85.0f) * (h - 92.0f);
        const float d = e.position.getDistanceFrom({ sx, sy });
        if (d < minDist)
        {
            minDist = d;
            hitId = t.id;
        }
    }

    if (hitId != 0)
    {
        selectedTrackId = hitId;
        if (selectionChangedCb)
            selectionChangedCb();
    }

    if (auto* targetApvts = processor.getStageHub().findApvts(selectedTrackId))
    {
        isDragging = true;
        if (auto* p = targetApvts->getParameter("pan")) p->beginChangeGesture();
        if (auto* r = targetApvts->getParameter("reverb")) r->beginChangeGesture();
        updateNodeFromMouse(e.position);
    }
}

void StageCanvasComponent::mouseDrag(const juce::MouseEvent& e)
{
    if (isDragging)
        updateNodeFromMouse(e.position);
}

void StageCanvasComponent::mouseUp(const juce::MouseEvent&)
{
    if (!isDragging)
        return;
    isDragging = false;
    if (auto* targetApvts = processor.getStageHub().findApvts(selectedTrackId))
    {
        if (auto* p = targetApvts->getParameter("pan")) p->endChangeGesture();
        if (auto* r = targetApvts->getParameter("reverb")) r->endChangeGesture();
    }
}

AutoMixStageStudioAudioProcessorEditor::AutoMixStageStudioAudioProcessorEditor(AutoMixStageStudioAudioProcessor& p)
    : AudioProcessorEditor(&p),
      audioProcessor(p),
      selectedTrackId(p.getInstanceId()),
      stageCanvas(p, selectedTrackId, [this] { syncControlsFromSelectedTrack(); })
{
    setSize(800, 600);
    addAndMakeVisible(stageCanvas);

    genreBox.addItemList({ "Rock Latino", "Rock", "Pop", "Balada", "Acustico", "Electronica" }, 1);
    roleBox.addItemList({
        "Voz Principal", "Coros", "Guitarra Solo", "Guitarra Ritmica",
        "Guitarra Acustica", "Bajo", "Bombo (Kick)", "Tarola / Caja",
        "Overheads", "Teclado / Piano", "Sintetizador", "Percusion", "General"
    }, 1);

    addAndMakeVisible(genreBox);
    addAndMakeVisible(roleBox);
    addAndMakeVisible(autoDetectButton);
    addAndMakeVisible(muteButton);

    muteButton.setClickingTogglesState(true);
    muteButton.setColour(juce::TextButton::buttonOnColourId, juce::Colour(0xfff43f5e));

    genreBox.onChange = [this]
    {
        const int g = genreBox.getSelectedItemIndex();
        if (g >= 0)
        {
            audioProcessor.getStageHub().setGlobalGenreAndApplyAll(g);
            syncControlsFromSelectedTrack();
        }
    };

    roleBox.onChange = [this]
    {
        const int r = roleBox.getSelectedItemIndex();
        if (r < 0) return;
        if (auto* targetApvts = audioProcessor.getStageHub().findApvts(selectedTrackId))
        {
            const int g = audioProcessor.getStageHub().getGlobalGenre();
            applyPresetToApvts(*targetApvts, g, r);
            syncControlsFromSelectedTrack();
        }
    };

    autoDetectButton.onClick = [this]
    {
        if (auto* targetApvts = audioProcessor.getStageHub().findApvts(selectedTrackId))
        {
            const auto name = audioProcessor.getStageHub().getTrackName(selectedTrackId);
            const int r = name.isNotEmpty()
                ? detectInstrumentRoleIndex(name)
                : (int)targetApvts->getRawParameterValue("role")->load();
            const int g = audioProcessor.getStageHub().getGlobalGenre();
            applyPresetToApvts(*targetApvts, g, r);
            syncControlsFromSelectedTrack();
        }
    };

    muteButton.onClick = [this]
    {
        setSelectedParam("mute", muteButton.getToggleState() ? 1.0f : 0.0f, true, true);
    };

    setupKnob(panSlider, panLabel, "Panorama (%)", -100.0, 100.0, 1.0, "pan");
    setupKnob(gainSlider, gainLabel, "Fader (dB)", -24.0, 6.0, 0.1, "gain");
    setupKnob(reverbSlider, reverbLabel, "Reverb (%)", 0.0, 85.0, 1.0, "reverb");
    setupKnob(eqLowSlider, eqLowLabel, "Bajos 150Hz", -12.0, 12.0, 0.1, "eqLow");
    setupKnob(eqMidSlider, eqMidLabel, "Medios 1.2k", -12.0, 12.0, 0.1, "eqMid");
    setupKnob(eqHighSlider, eqHighLabel, "Agudos 6k", -12.0, 12.0, 0.1, "eqHigh");

    syncControlsFromSelectedTrack();
    startTimerHz(30);
}

AutoMixStageStudioAudioProcessorEditor::~AutoMixStageStudioAudioProcessorEditor()
{
    stopTimer();
}

void AutoMixStageStudioAudioProcessorEditor::setupKnob(juce::Slider& s, juce::Label& l,
                                                     const juce::String& text,
                                                     double minV, double maxV, double step,
                                                     const char* paramId)
{
    s.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    s.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 64, 18);
    s.setRange(minV, maxV, step);
    s.setColour(juce::Slider::rotarySliderFillColourId, juce::Colour(0xff38bdf8));
    s.setColour(juce::Slider::thumbColourId, juce::Colours::white);

    s.onDragStart = [this, &s, paramId] { setSelectedParam(paramId, (float)s.getValue(), true, false); };
    s.onValueChange = [this, &s, paramId] { setSelectedParam(paramId, (float)s.getValue(), false, false); };
    s.onDragEnd = [this, &s, paramId] { setSelectedParam(paramId, (float)s.getValue(), false, true); };

    addAndMakeVisible(s);

    l.setText(text, juce::dontSendNotification);
    l.setJustificationType(juce::Justification::centred);
    l.setFont(11.0f);
    l.setColour(juce::Label::textColourId, juce::Colour(0xff94a3b8));
    addAndMakeVisible(l);
}

void AutoMixStageStudioAudioProcessorEditor::setSelectedParam(const char* paramId, float realValue,
                                                              bool gestureStart, bool gestureEnd)
{
    auto* targetApvts = audioProcessor.getStageHub().findApvts(selectedTrackId);
    if (targetApvts == nullptr)
        return;

    if (auto* param = targetApvts->getParameter(paramId))
    {
        if (gestureStart) param->beginChangeGesture();
        param->setValueNotifyingHost(param->convertTo0to1(realValue));
        if (gestureEnd) param->endChangeGesture();
    }
}

void AutoMixStageStudioAudioProcessorEditor::syncControlsFromSelectedTrack()
{
    auto* targetApvts = audioProcessor.getStageHub().findApvts(selectedTrackId);
    if (targetApvts == nullptr)
    {
        selectedTrackId = audioProcessor.getInstanceId();
        targetApvts = &audioProcessor.apvts;
    }

    genreBox.setSelectedItemIndex(audioProcessor.getStageHub().getGlobalGenre(), juce::dontSendNotification);
    roleBox.setSelectedItemIndex((int)targetApvts->getRawParameterValue("role")->load(), juce::dontSendNotification);
    muteButton.setToggleState(targetApvts->getRawParameterValue("mute")->load() > 0.5f, juce::dontSendNotification);

    if (!panSlider.isMouseButtonDown())
        panSlider.setValue(targetApvts->getRawParameterValue("pan")->load(), juce::dontSendNotification);
    if (!gainSlider.isMouseButtonDown())
        gainSlider.setValue(targetApvts->getRawParameterValue("gain")->load(), juce::dontSendNotification);
    if (!reverbSlider.isMouseButtonDown())
        reverbSlider.setValue(targetApvts->getRawParameterValue("reverb")->load(), juce::dontSendNotification);
    if (!eqLowSlider.isMouseButtonDown())
        eqLowSlider.setValue(targetApvts->getRawParameterValue("eqLow")->load(), juce::dontSendNotification);
    if (!eqMidSlider.isMouseButtonDown())
        eqMidSlider.setValue(targetApvts->getRawParameterValue("eqMid")->load(), juce::dontSendNotification);
    if (!eqHighSlider.isMouseButtonDown())
        eqHighSlider.setValue(targetApvts->getRawParameterValue("eqHigh")->load(), juce::dontSendNotification);
}

void AutoMixStageStudioAudioProcessorEditor::timerCallback()
{
    syncControlsFromSelectedTrack();
    stageCanvas.repaint();
    repaint(12, 78, 776, 510);
}

void AutoMixStageStudioAudioProcessorEditor::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colour(0xff020617));

    g.setColour(juce::Colour(0xff0f172a));
    g.fillRoundedRectangle(12.0f, 12.0f, 776.0f, 54.0f, 10.0f);
    g.setColour(juce::Colour(0xff1e293b));
    g.drawRoundedRectangle(12.0f, 12.0f, 776.0f, 54.0f, 10.0f, 1.0f);

    const auto selName = audioProcessor.getStageHub().getTrackName(selectedTrackId);
    const auto count = (int)audioProcessor.getStageHub().getSnapshots().size();

    g.setColour(juce::Colour(0xff38bdf8));
    g.setFont(juce::Font(17.0f, juce::Font::bold));
    g.drawText("AutoMix Stage Studio", 24, 17, 230, 22, juce::Justification::left);
    g.setColour(juce::Colour(0xff94a3b8));
    g.setFont(11.0f);
    g.drawText("Hub: " + juce::String(count) + " pistas · Editando: " + selName,
               24, 40, 290, 16, juce::Justification::left);

    g.setColour(juce::Colour(0xff0f172a));
    g.fillRoundedRectangle(476.0f, 78.0f, 312.0f, 486.0f, 10.0f);
    g.setColour(juce::Colour(0xff1e293b));
    g.drawRoundedRectangle(476.0f, 78.0f, 312.0f, 486.0f, 10.0f, 1.0f);

    g.setColour(juce::Colour(0xffe2e8f0));
    g.setFont(juce::Font(13.0f, juce::Font::bold));
    g.drawText(selName, 490, 86, 284, 18, juce::Justification::centred, true);

    g.setColour(juce::Colour(0xff0f172a));
    g.fillRoundedRectangle(12.0f, 484.0f, 452.0f, 80.0f, 10.0f);
    g.setColour(juce::Colour(0xff1e293b));
    g.drawRoundedRectangle(12.0f, 484.0f, 452.0f, 80.0f, 10.0f, 1.0f);

    auto drawMeter = [&](float x, float y, float w, float level, juce::Colour col, const juce::String& lbl)
    {
        g.setColour(juce::Colour(0xff94a3b8));
        g.setFont(10.0f);
        g.drawText(lbl, (int)x, (int)y - 14, (int)w, 12, juce::Justification::left);
        g.setColour(juce::Colour(0xff1e293b));
        g.fillRoundedRectangle(x, y, w, 8.0f, 3.0f);
        g.setColour(col);
        g.fillRoundedRectangle(x, y, w * juce::jlimit(0.0f, 1.0f, level), 8.0f, 3.0f);
    };

    drawMeter(26.0f, 510.0f, 200.0f, audioProcessor.inPeakL.load(), juce::Colour(0xff64748b), "ENTRADA L");
    drawMeter(26.0f, 536.0f, 200.0f, audioProcessor.inPeakR.load(), juce::Colour(0xff64748b), "ENTRADA R");
    drawMeter(246.0f, 510.0f, 200.0f, audioProcessor.outPeakL.load(), juce::Colour(0xff38bdf8), "SALIDA STAGE L");
    drawMeter(246.0f, 536.0f, 200.0f, audioProcessor.outPeakR.load(), juce::Colour(0xfff43f5e), "SALIDA STAGE R");
}

void AutoMixStageStudioAudioProcessorEditor::resized()
{
    genreBox.setBounds(330, 24, 140, 30);
    roleBox.setBounds(480, 24, 180, 30);
    autoDetectButton.setBounds(670, 24, 54, 30);
    muteButton.setBounds(730, 24, 48, 30);

    stageCanvas.setBounds(12, 78, 452, 394);

    auto placeKnob = [](juce::Slider& s, juce::Label& l, int x, int y)
    {
        l.setBounds(x, y, 92, 16);
        s.setBounds(x + 4, y + 18, 84, 88);
    };

    placeKnob(panSlider, panLabel, 490, 114);
    placeKnob(gainSlider, gainLabel, 586, 114);
    placeKnob(reverbSlider, reverbLabel, 682, 114);

    placeKnob(eqLowSlider, eqLowLabel, 490, 260);
    placeKnob(eqMidSlider, eqMidLabel, 586, 260);
    placeKnob(eqHighSlider, eqHighLabel, 682, 260);
}