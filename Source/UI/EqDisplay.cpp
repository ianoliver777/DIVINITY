#include "EqDisplay.h"
#include "../DSP/EqMath.h"
#include "../DSP/FxCatalog.h"
#include "DivinityLookAndFeel.h"

namespace divinity::ui
{
using namespace fxids;

juce::Colour EqDisplay::bandColour (int b)
{
    static const juce::uint32 c[eq::kBands] = { 0xffff6b5b, 0xffffb547, 0xfff5e663, 0xff7ee081, 0xff4fd6c8, 0xff5aa9ff, 0xff9d7bff, 0xffff6fc8 };
    return juce::Colour (c[juce::jlimit (0, eq::kBands - 1, b)]);
}

EqDisplay::EqDisplay (DivinityProcessor& p) : proc (p)
{
    ring.assign ((size_t) kSize, 0.0f);
    smooth.assign ((size_t) kSize / 2, -120.0f);
    pull.assign ((size_t) ScopeFifo::kSize, 0.0f);
    fftData.assign ((size_t) kSize * 2, 0.0f);
    setTooltip ("Drag a point to move a band (frequency / gain). Scroll on it for Q. Double-click empty space to add a band, "
                "double-click a point to remove it. Right-click a point for its shape (bell, shelves, cuts, notch).");
    startTimerHz (30);
}

float EqDisplay::get (int b, const char* what) const
{
    if (auto* v = proc.apvts.getRawParameterValue (eqBand (b, what))) return v->load();
    return 0.0f;
}

void EqDisplay::set (int b, const char* what, float v)
{
    if (auto* prm = proc.apvts.getParameter (eqBand (b, what)))
        prm->setValueNotifyingHost (prm->convertTo0to1 (prm->getNormalisableRange().snapToLegalValue (v)));
}

void EqDisplay::gesture (int b, bool begin)
{
    for (auto* w : { "freq", "gain", "q" })
        if (auto* prm = proc.apvts.getParameter (eqBand (b, w))) { if (begin) prm->beginChangeGesture(); else prm->endChangeGesture(); }
}

float EqDisplay::xForFreq (double f) const
{
    const auto r = plot();
    return r.getX() + r.getWidth() * (float) (std::log (juce::jlimit (20.0, 20000.0, f) / 20.0) / std::log (1000.0));
}
double EqDisplay::freqForX (float x) const
{
    const auto r = plot();
    return 20.0 * std::pow (1000.0, juce::jlimit (0.0, 1.0, (double) ((x - r.getX()) / r.getWidth())));
}
float EqDisplay::yForDb (double db) const
{
    const auto r = plot().reduced (0.0f, 14.0f);
    return (float) juce::jmap (juce::jlimit (-kRangeDb * 1.4, kRangeDb * 1.4, db), -kRangeDb, kRangeDb, (double) r.getBottom(), (double) r.getY());
}
double EqDisplay::dbForY (float y) const
{
    const auto r = plot().reduced (0.0f, 14.0f);
    return juce::jlimit (-24.0, 24.0, juce::jmap ((double) y, (double) r.getBottom(), (double) r.getY(), -kRangeDb, kRangeDb));
}

juce::Point<float> EqDisplay::nodePos (int b) const
{
    const int t = bandType (b);
    return { xForFreq (get (b, "freq")), yForDb (eq::hasGain (t) ? get (b, "gain") : 0.0) };
}

int EqDisplay::nodeAt (juce::Point<float> pt) const
{
    int best = -1; float bestD = 11.0f;
    for (int b = 0; b < eq::kBands; ++b)
    {
        if (! bandOn (b)) continue;
        const float d = nodePos (b).getDistanceFrom (pt);
        if (d < bestD) { bestD = d; best = b; }
    }
    return best;
}

void EqDisplay::timerCallback()
{
    if (! isShowing()) return;
    const int n = proc.scope.pull (cursor, pull.data(), (int) pull.size());
    for (int i = 0; i < n; ++i) { ring[(size_t) writePos] = pull[(size_t) i]; writePos = (writePos + 1) % kSize; }
    for (int i = 0; i < kSize; ++i) fftData[(size_t) i] = ring[(size_t) ((writePos + i) % kSize)];
    std::fill (fftData.begin() + kSize, fftData.end(), 0.0f);
    window.multiplyWithWindowingTable (fftData.data(), (size_t) kSize);
    fft.performFrequencyOnlyForwardTransform (fftData.data());
    for (int b = 0; b < kSize / 2; ++b)
    {
        const float db = juce::Decibels::gainToDecibels (fftData[(size_t) b] * 4.0f / kSize, -120.0f);
        auto& s = smooth[(size_t) b];
        s = db > s ? s + 0.5f * (db - s) : s + 0.12f * (db - s);
    }
    repaint();
}

void EqDisplay::paint (juce::Graphics& g)
{
    const auto r = plot();
    const double fs = proc.getSampleRate() > 0 ? proc.getSampleRate() : 48000.0;
    // dark analyzer panel in both skins, like the classic studio EQs
    g.setGradientFill (juce::ColourGradient (juce::Colour (0xff23262d), r.getX(), r.getY(), juce::Colour (0xff15171b), r.getX(), r.getBottom(), false));
    g.fillRoundedRectangle (r, 8.0f);

    // grid
    g.setFont (font (10.0f, Weight::Medium));
    for (double f : { 20.0, 50.0, 100.0, 200.0, 500.0, 1000.0, 2000.0, 5000.0, 10000.0, 20000.0 })
    {
        const float x = xForFreq (f);
        g.setColour (juce::Colours::white.withAlpha (0.06f));
        g.drawVerticalLine ((int) x, r.getY() + 4, r.getBottom() - 16);
        g.setColour (juce::Colours::white.withAlpha (0.38f));
        const auto lbl = f >= 1000.0 ? juce::String ((int) (f / 1000.0)) + "k" : juce::String ((int) f);
        g.drawText (lbl, (int) x - 20, (int) r.getBottom() - 15, 40, 13, juce::Justification::centred);
    }
    for (double db : { -18.0, -12.0, -6.0, 0.0, 6.0, 12.0, 18.0 })
    {
        const float y = yForDb (db);
        g.setColour (juce::Colours::white.withAlpha (db == 0.0 ? 0.14f : 0.05f));
        g.drawHorizontalLine ((int) y, r.getX() + 4, r.getRight() - 30);
        g.setColour (juce::Colours::white.withAlpha (0.34f));
        g.drawText ((db > 0 ? "+" : "") + juce::String ((int) db), (int) r.getRight() - 30, (int) y - 7, 26, 14, juce::Justification::centredRight);
    }

    // live spectrum (post)
    {
        juce::Path spec;
        const int pts = juce::jmax (64, (int) r.getWidth() / 2);
        const float bottom = r.getBottom() - 16.0f;
        spec.startNewSubPath (r.getX(), bottom);
        for (int i = 0; i <= pts; ++i)
        {
            const double f = 20.0 * std::pow (1000.0, (double) i / pts);
            const double bin = f / fs * kSize;
            const int b0 = juce::jlimit (1, kSize / 2 - 2, (int) bin);
            const float frac = (float) juce::jlimit (0.0, 1.0, bin - b0);
            const float db = smooth[(size_t) b0] + frac * (smooth[(size_t) b0 + 1] - smooth[(size_t) b0]) + 4.5f * (float) std::log2 (f / 1000.0);
            const float y = juce::jmap (juce::jlimit (-90.0f, 0.0f, db), -90.0f, 0.0f, bottom, r.getY() + 8.0f);
            spec.lineTo (r.getX() + r.getWidth() * (float) i / pts, y);
        }
        spec.lineTo (r.getRight(), bottom);
        spec.closeSubPath();
        g.setGradientFill (juce::ColourGradient (juce::Colour (0x5579aee0), 0, r.getY(), juce::Colour (0x1179aee0), 0, bottom, false));
        g.fillPath (spec);
    }

    // per-band curves (tinted) and the summed curve
    const int N = juce::jmax (100, (int) r.getWidth() / 2);
    std::vector<double> total ((size_t) N + 1, 0.0);
    const bool eqOnNow = proc.apvts.getRawParameterValue (eqOn)->load() > 0.5f;
    for (int b = 0; b < eq::kBands; ++b)
    {
        if (! bandOn (b)) continue;
        const int t = bandType (b);
        const double f0 = get (b, "freq"), gdb = get (b, "gain"), q = get (b, "q");
        juce::Path band;
        const float y0 = yForDb (0.0);
        band.startNewSubPath (r.getX(), y0);
        for (int i = 0; i <= N; ++i)
        {
            const double f = 20.0 * std::pow (1000.0, (double) i / N);
            const double m = eq::magnitudeDb (t, fs, f0, gdb, q, f);
            total[(size_t) i] += m;
            band.lineTo (r.getX() + r.getWidth() * (float) i / N, yForDb (m));
        }
        band.lineTo (r.getRight(), y0);
        band.closeSubPath();
        const auto col = bandColour (b);
        g.setColour (col.withAlpha (b == selected ? 0.22f : 0.10f));
        g.fillPath (band);
    }
    juce::Path sum;
    for (int i = 0; i <= N; ++i)
    {
        const float x = r.getX() + r.getWidth() * (float) i / N, y = yForDb (total[(size_t) i]);
        if (i == 0) sum.startNewSubPath (x, y); else sum.lineTo (x, y);
    }
    g.setColour (juce::Colour (0xfff3e7b8).withAlpha (eqOnNow ? 0.35f : 0.12f));
    g.strokePath (sum, juce::PathStrokeType (5.0f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
    g.setColour (juce::Colour (0xfff3e7b8).withAlpha (eqOnNow ? 1.0f : 0.4f));
    g.strokePath (sum, juce::PathStrokeType (2.0f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

    // nodes
    for (int b = 0; b < eq::kBands; ++b)
    {
        if (! bandOn (b)) continue;
        const auto pt = nodePos (b);
        const auto col = bandColour (b);
        const float rad = (b == selected || b == hover) ? 10.0f : 8.5f;
        if (b == selected) { g.setColour (col.withAlpha (0.25f)); g.fillEllipse (juce::Rectangle<float> (rad * 3.2f, rad * 3.2f).withCentre (pt)); }
        g.setColour (col);
        g.fillEllipse (juce::Rectangle<float> (rad * 2, rad * 2).withCentre (pt));
        g.setColour (juce::Colour (0xff15171b));
        g.setFont (font (11.0f, Weight::SemiBold));
        g.drawText (juce::String (b + 1), juce::Rectangle<float> (rad * 2, rad * 2).withCentre (pt), juce::Justification::centred);
    }

    // readout for the hovered / dragged band
    const int show = dragging >= 0 ? dragging : hover;
    if (show >= 0)
    {
        const int t = bandType (show);
        const double f = get (show, "freq");
        juce::String txt = (f >= 1000.0 ? juce::String (f / 1000.0, 2) + " kHz" : juce::String (juce::roundToInt (f)) + " Hz");
        if (eq::hasGain (t)) txt << "   " << (get (show, "gain") > 0 ? "+" : "") << juce::String (get (show, "gain"), 1) << " dB";
        txt << "   Q " << juce::String (get (show, "q"), 2) << "   " << eq::typeNames()[t];
        const auto pt = nodePos (show);
        auto box = juce::Rectangle<float> (210.0f, 22.0f).withCentre ({ pt.x, pt.y - 26.0f });
        box = box.constrainedWithin (r.reduced (4.0f));
        g.setColour (juce::Colour (0xe0101215)); g.fillRoundedRectangle (box, 5.0f);
        g.setColour (bandColour (show)); g.drawRoundedRectangle (box, 5.0f, 1.0f);
        g.setColour (juce::Colours::white.withAlpha (0.9f)); g.setFont (font (11.0f, Weight::Medium));
        g.drawText (txt, box, juce::Justification::centred);
    }
    if (! eqOnNow)
    {
        g.setColour (juce::Colours::white.withAlpha (0.55f));
        g.setFont (font (12.0f, Weight::SemiBold, 0.12f));
        g.drawText ("EQ IS OFF - SWITCH IT ON IN THE CHAIN", r.withHeight (26.0f).translated (0, 6), juce::Justification::centred);
    }
}

void EqDisplay::mouseMove (const juce::MouseEvent& e)
{
    const int h = nodeAt (e.position);
    if (h != hover) { hover = h; repaint(); }
}

void EqDisplay::mouseDown (const juce::MouseEvent& e)
{
    const int b = nodeAt (e.position);
    if (b < 0) return;
    selected = b;
    if (onSelect) onSelect (b);
    if (e.mods.isPopupMenu()) { showBandMenu (b); return; }
    dragging = b;
    gesture (b, true);
    repaint();
}

void EqDisplay::mouseDrag (const juce::MouseEvent& e)
{
    if (dragging < 0) return;
    set (dragging, "freq", (float) freqForX (e.position.x));
    if (eq::hasGain (bandType (dragging)) && ! e.mods.isShiftDown()) set (dragging, "gain", (float) dbForY (e.position.y));
    repaint();
}

void EqDisplay::mouseUp (const juce::MouseEvent&)
{
    if (dragging >= 0) gesture (dragging, false);
    dragging = -1;
    repaint();
}

void EqDisplay::mouseDoubleClick (const juce::MouseEvent& e)
{
    const int b = nodeAt (e.position);
    if (b >= 0)
    {
        if (auto* prm = proc.apvts.getParameter (eqBand (b, "on"))) { prm->beginChangeGesture(); prm->setValueNotifyingHost (0.0f); prm->endChangeGesture(); }
        repaint();
        return;
    }
    for (int n = 0; n < eq::kBands; ++n)   // add: first switched-off band
        if (! bandOn (n))
        {
            if (auto* eqp = proc.apvts.getParameter (eqOn)) if (eqp->getValue() < 0.5f) eqp->setValueNotifyingHost (1.0f);
            gesture (n, true);
            if (auto* prm = proc.apvts.getParameter (eqBand (n, "on"))) prm->setValueNotifyingHost (1.0f);
            if (auto* prm = proc.apvts.getParameter (eqBand (n, "type"))) prm->setValueNotifyingHost (prm->convertTo0to1 ((float) eq::Bell));
            set (n, "freq", (float) freqForX (e.position.x));
            set (n, "gain", (float) dbForY (e.position.y));
            set (n, "q", 1.0f);
            gesture (n, false);
            selected = n;
            if (onSelect) onSelect (n);
            repaint();
            return;
        }
}

void EqDisplay::mouseWheelMove (const juce::MouseEvent& e, const juce::MouseWheelDetails& w)
{
    int b = nodeAt (e.position);
    if (b < 0) b = (hover >= 0 ? hover : -1);
    if (b < 0) return;
    const float q = get (b, "q") * std::pow (2.0f, w.deltaY * (w.isReversed ? -1.0f : 1.0f) * 1.5f);
    set (b, "q", juce::jlimit (0.1f, 18.0f, q));
    repaint();
}

void EqDisplay::showBandMenu (int b)
{
    juce::PopupMenu m;
    const auto names = eq::typeNames();
    for (int t = 0; t < names.size(); ++t) m.addItem (t + 1, names[t], true, bandType (b) == t);
    m.addSeparator();
    m.addItem (100, "Remove band");
    juce::Component::SafePointer<EqDisplay> safe (this);
    m.showMenuAsync (juce::PopupMenu::Options().withTargetComponent (this).withMousePosition(), [safe, b] (int r)
    {
        if (safe == nullptr || r == 0) return;
        auto* prm = safe->proc.apvts.getParameter (eqBand (b, r == 100 ? "on" : "type"));
        if (prm == nullptr) return;
        prm->beginChangeGesture();
        prm->setValueNotifyingHost (r == 100 ? 0.0f : prm->convertTo0to1 ((float) (r - 1)));
        prm->endChangeGesture();
        safe->repaint();
    });
}

//==============================================================================
EqEditor::EqEditor (DivinityProcessor& p) : proc (p), display (p)
{
    addAndMakeVisible (display);
    display.onSelect = [this] (int b) { select (b); };
    for (int b = 0; b < eq::kBands; ++b)
    {
        auto* btn = bandButtons.add (new BandChip (b));
        btn->onClick = [this, b] { select (b); };
        btn->setTooltip ("Band " + juce::String (b + 1));
        addAndMakeVisible (btn);
        auto* pw = powers.add (new PowerButton (p.apvts, eqBand (b, "on")));
        pw->setTooltip ("Band " + juce::String (b + 1) + " on / off");
        addChildComponent (pw);
        knobs.add (new Knob (p.apvts, eqBand (b, "freq"), "FREQ"));
        knobs.add (new Knob (p.apvts, eqBand (b, "gain"), "GAIN"));
        knobs.add (new Knob (p.apvts, eqBand (b, "q"), "Q"));
    }
    for (auto* k : knobs) addChildComponent (k);
    type.addItemList (eq::typeNames(), 1);
    addAndMakeVisible (type);
    select (0);
    startTimerHz (10);
}

void EqEditor::timerCallback()
{
    for (auto* c : bandButtons)
    {
        const bool on = proc.apvts.getRawParameterValue (eqBand (c->band, "on"))->load() > 0.5f;
        if (on != c->bandEnabled) { c->bandEnabled = on; c->repaint(); }
    }
}

void EqEditor::BandChip::paintButton (juce::Graphics& g, bool over, bool)
{
    auto r = getLocalBounds().toFloat().reduced (2.0f);
    const auto col = EqDisplay::bandColour (band);
    const bool sel = getToggleState();
    g.setColour (col.withAlpha (sel ? 1.0f : bandEnabled ? 0.55f : 0.16f));
    g.fillEllipse (r);
    if (over || sel) { g.setColour (col); g.drawEllipse (r.expanded (1.5f), 1.4f); }
    g.setColour (sel || bandEnabled ? juce::Colour (0xff15171b) : colours::textDim);
    g.setFont (font (12.0f, Weight::SemiBold));
    g.drawText (getButtonText(), r, juce::Justification::centred);
}

void EqEditor::select (int b)
{
    current = juce::jlimit (0, eq::kBands - 1, b);
    for (int i = 0; i < bandButtons.size(); ++i) bandButtons[i]->setToggleState (i == current, juce::dontSendNotification);
    for (int i = 0; i < knobs.size(); ++i) knobs[i]->setVisible (i / 3 == current);
    for (int i = 0; i < powers.size(); ++i) powers[i]->setVisible (i == current);
    typeAttach.reset();
    typeAttach = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment> (proc.apvts, eqBand (current, "type"), type);
    display.setSelected (current);
    resized();
    repaint();
}

void EqEditor::paint (juce::Graphics& g)
{
    g.setColour (EqDisplay::bandColour (current));
    g.setFont (font (12.0f, Weight::SemiBold, 0.1f));
    g.drawText ("BAND " + juce::String (current + 1), 14, getHeight() - 52, 80, 16, juce::Justification::centredLeft);
}

void EqEditor::resized()
{
    auto r = getLocalBounds();
    auto strip = r.removeFromBottom (78);
    display.setBounds (r.reduced (8, 4));
    auto row = strip.reduced (10, 6);
    row.removeFromLeft (80);
    for (auto* b : bandButtons) { b->setBounds (row.removeFromLeft (30).withSizeKeepingCentre (28, 28)); row.removeFromLeft (3); }
    row.removeFromLeft (12);
    powers[current]->setBounds (row.removeFromLeft (40).withSizeKeepingCentre (28, 28));
    type.setBounds (row.removeFromLeft (130).withSizeKeepingCentre (130, 28));
    row.removeFromLeft (10);
    for (int k = 0; k < 3; ++k) knobs[current * 3 + k]->setBounds (row.removeFromLeft (110));
}
}
