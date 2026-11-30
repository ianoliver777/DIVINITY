#pragma once
// 1.3 parametric EQ editor in the style of the big modern EQ plug-ins: dark display with a live
// spectrum, the summed curve, a tinted curve per band and numbered draggable nodes, plus a band strip.
#include <juce_gui_basics/juce_gui_basics.h>
#include <juce_dsp/juce_dsp.h>
#include "../PluginProcessor.h"
#include "Components.h"

namespace divinity::ui
{
class EqDisplay : public juce::Component, public juce::SettableTooltipClient, private juce::Timer
{
public:
    explicit EqDisplay (DivinityProcessor& p);
    void paint (juce::Graphics&) override;
    void mouseDown (const juce::MouseEvent&) override;
    void mouseDrag (const juce::MouseEvent&) override;
    void mouseUp (const juce::MouseEvent&) override;
    void mouseDoubleClick (const juce::MouseEvent&) override;
    void mouseMove (const juce::MouseEvent&) override;
    void mouseExit (const juce::MouseEvent&) override { hover = -1; repaint(); }
    void mouseWheelMove (const juce::MouseEvent&, const juce::MouseWheelDetails&) override;
    std::function<void (int)> onSelect;   // band selected in the display
    int getSelected() const noexcept { return selected; }
    void setSelected (int b) { selected = b; repaint(); }
    static juce::Colour bandColour (int b);

private:
    void timerCallback() override;
    float get (int b, const char* what) const;
    void set (int b, const char* what, float v);
    void gesture (int b, bool begin);
    juce::Rectangle<float> plot() const { return getLocalBounds().toFloat().reduced (1.0f); }
    float xForFreq (double f) const;
    double freqForX (float x) const;
    float yForDb (double db) const;
    double dbForY (float y) const;
    juce::Point<float> nodePos (int b) const;
    int nodeAt (juce::Point<float>) const;
    bool bandOn (int b) const { return get (b, "on") > 0.5f; }
    int bandType (int b) const { return juce::jlimit (0, 7, (int) std::lround (get (b, "type"))); }
    void showBandMenu (int b);

    DivinityProcessor& proc;
    static constexpr int kOrder = 12, kSize = 1 << kOrder;
    juce::dsp::FFT fft { kOrder };
    juce::dsp::WindowingFunction<float> window { (size_t) kSize, juce::dsp::WindowingFunction<float>::hann };
    std::vector<float> ring, smooth, pull, fftData;
    int writePos = 0;
    juce::int64 cursor = -1;
    int selected = 0, hover = -1, dragging = -1;
    static constexpr double kRangeDb = 18.0;
};

/** Band strip under the display: band buttons, on / type, and FREQ / GAIN / Q knobs for the selected band. */
class EqEditor : public juce::Component, private juce::Timer
{
public:
    explicit EqEditor (DivinityProcessor& p);
    void resized() override;
    void paint (juce::Graphics&) override;
private:
    void select (int b);
    void timerCallback() override;
    DivinityProcessor& proc;
    EqDisplay display;
    struct BandChip : juce::Button
    {
        BandChip (int b) : juce::Button (juce::String (b + 1)), band (b) {}
        void paintButton (juce::Graphics&, bool over, bool down) override;
        int band; bool bandEnabled = false;
    };
    juce::OwnedArray<BandChip> bandButtons;
    juce::OwnedArray<PowerButton> powers;   // one per band (only the selected one shows)
    juce::ComboBox type;
    juce::OwnedArray<Knob> knobs;   // 3 per band (freq, gain, q)
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> typeAttach;
    int current = 0;
};
}
