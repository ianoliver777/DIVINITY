#include "Parameters.h"
#include "DSP/SoulEngine.h"
#include "DSP/FxCatalog.h"
#include "DSP/EqMath.h"
#include "DSP/Arpeggiator.h"
#include "DSP/Wavetables.h"

namespace divinity
{
using APF  = juce::AudioParameterFloat;
using APC  = juce::AudioParameterChoice;
using APB  = juce::AudioParameterBool;
using API  = juce::AudioParameterInt;
using Attr = juce::AudioParameterFloatAttributes;

//==============================================================================
juce::StringArray modSourceNames()
{
    return { "-", "LFO 1", "LFO 2", "LFO 3", "LFO 4", "ENV 1", "ENV 2", "ENV 3",
             "Velocity", "Mod Wheel", "Aftertouch", "Pitch Bend", "Note",
             "Macro 1", "Macro 2", "Macro 3", "Macro 4", "Soul X", "Soul Y",
             "ENV 4", "Macro 5", "Macro 6", "Macro 7", "Macro 8", "Random", "Step",
             "MPE Pressure", "MPE Slide" };
}

juce::StringArray modDestNames()
{
    return { "-",
             "Osc A Pitch", "Osc B Pitch", "Osc C Pitch",
             "Osc A WT Pos", "Osc B WT Pos", "Osc C WT Pos",
             "Osc A Level", "Osc B Level", "Osc C Level",
             "Osc A Fold", "Osc B Fold", "Osc C Fold",
             "Osc A PWM", "Osc B PWM", "Osc C PWM",
             "Osc A Detune", "Osc B Detune", "Osc C Detune",
             "Sub Level", "Noise Level",
             "Filter 1 Cutoff", "Filter 1 Res", "Filter 1 Drive",
             "Filter 2 Cutoff", "Filter 2 Res", "Filter 2 Drive",
             "Amp", "Pan",
             "LFO 1 Rate", "LFO 2 Rate", "LFO 3 Rate", "LFO 4 Rate",
             "Saturation", "Chorus Depth", "Delay Mix", "Reverb Mix",
             "Soul X", "Soul Y", "Divine Amount",
             "Osc D Pitch", "Osc D WT Pos", "Osc D Level", "Osc D Fold", "Osc D PWM", "Osc D Detune",
             "Sampler Level", "Sampler Pitch", "Sampler Start",
             "Osc A Warp", "Osc B Warp", "Osc C Warp", "Osc D Warp" };
}

juce::StringArray wavetableNames()
{
    // the six originals keep their indices (sessions store the index); the 0.7.0 library is appended
    juce::StringArray n { "Basic Shapes", "Harmonic Sweep", "Formant Vox", "Pulse Grit", "Glass Halo", "Hollow Organ" };
    for (int i = 0; i < libraryTableCount(); ++i) n.add (libraryTableName (i));
    return n;
}

juce::StringArray oscTableChoiceNames()
{
    auto n = wavetableNames();
    n.add ("User Wavetable");   // index == bank.getNumTables(): this oscillator's imported table
    return n;
}

juce::StringArray warpModeNames() { return { "No Warp", "Sync", "FM", "AM", "Bend +", "Bend -", "PWM", "Phase Dist", "Mirror" }; }
juce::StringArray qualityNames()  { return { "Eco", "Standard", "HQ" }; }

juce::StringArray filterTypeNames()
{
    return { "Off", "MG Low 24", "Low Pass 12", "High Pass 12", "Band Pass", "Notch", "Peak", "Comb +",
             "Low Pass 24", "High Pass 24", "Comb -", "Formant" };
}

static const double kLfoBeats[] = { 16.0, 8.0, 4.0, 2.0, 1.0, 0.5, 0.25, 0.125, 1.5, 0.75, 2.0 / 3.0, 1.0 / 3.0 };

juce::StringArray lfoDivisionNames()
{
    return { "4 bars", "2 bars", "1 bar", "1/2", "1/4", "1/8", "1/16", "1/32", "1/4 D", "1/8 D", "1/4 T", "1/8 T" };
}

double lfoDivisionInBeats (int index)
{
    return kLfoBeats[juce::jlimit (0, (int) std::size (kLfoBeats) - 1, index)];
}

static const double kDelayBeats[] = { 0.125, 0.25, 0.5, 1.0, 0.1875, 0.375, 0.75, 1.5, 1.0 / 6.0, 1.0 / 3.0, 2.0 / 3.0 };

juce::StringArray delayDivisionNames()
{
    return { "1/32", "1/16", "1/8", "1/4", "1/16 D", "1/8 D", "1/4 D", "1/2 D", "1/16 T", "1/8 T", "1/4 T" };
}

double delayDivisionInBeats (int index)
{
    return kDelayBeats[juce::jlimit (0, (int) std::size (kDelayBeats) - 1, index)];
}

static const double kStepBeats[] = { 1.0, 0.5, 1.0 / 3.0, 0.25, 1.0 / 6.0, 0.125, 1.0 / 12.0, 0.75, 0.375 };

juce::StringArray stepRateNames()
{
    return { "1/4", "1/8", "1/8 T", "1/16", "1/16 T", "1/32", "1/32 T", "1/8 D", "1/16 D" };
}

double stepRateBeats (int index)
{
    return kStepBeats[juce::jlimit (0, (int) std::size (kStepBeats) - 1, index)];
}

juce::StringArray samplerSampleNames()
{
    return { "Hat Closed", "Hat Open", "Hat Metal", "Clap", "Snap", "Rim", "Shaker", "Perc Tick", "Kick Thump",
             "Sub Drop", "Impact Boom", "Reverse Swell", "Noise Riser", "Vinyl Crackle", "Tape Hiss", "Rain",
             "Wind", "Air Breath", "Choir Ahh", "Vox Chop Oh", "Vox Chop Ee", "Glass Hit", "Bell Strike",
             "Metal Hit", "Pluck Body", "Music Box",
             "Crash", "Ride", "Ride Bell", "Tom", "Snare", "Snare Trap", "Kick Punch", "Hat Tight", "Cymbal Swell",   // 2.4.0
             "User Sample" };
}

juce::StringArray subModeNames()
{
    return { "Sine -1", "Sine -2", "Triangle -1", "Triangle -2", "Square -1", "Square -2" };
}

bool isGlobalDest (ModDest d)
{
    return d == ModDest::SatDrive || d == ModDest::ChorusDepth || d == ModDest::DelayMix || d == ModDest::ReverbMix
        || d == ModDest::Lfo1Rate || d == ModDest::Lfo2Rate || d == ModDest::Lfo3Rate || d == ModDest::Lfo4Rate
        || d == ModDest::SoulX || d == ModDest::SoulY || d == ModDest::DivineAmount;
}

//==============================================================================
// Value formatting helpers — consistent across the whole plugin.
static Attr pct()
{
    return Attr().withStringFromValueFunction ([] (float v, int) { return juce::String (juce::roundToInt (v * 100.0f)) + "%"; })
                 .withValueFromStringFunction ([] (const juce::String& s) { return s.retainCharacters ("-0123456789.").getFloatValue() / 100.0f; })
                 .withLabel ("%");
}

static Attr bipolarPct()
{
    return Attr().withStringFromValueFunction ([] (float v, int)
                 {
                     auto n = juce::roundToInt (v * 100.0f);
                     return (n > 0 ? "+" : "") + juce::String (n) + "%";
                 })
                 .withValueFromStringFunction ([] (const juce::String& s) { return s.retainCharacters ("-0123456789.").getFloatValue() / 100.0f; });
}

static Attr seconds()
{
    return Attr().withStringFromValueFunction ([] (float v, int)
                 {
                     if (v < 1.0f) return juce::String (juce::roundToInt (v * 1000.0f)) + " ms";
                     return juce::String (v, 2) + " s";
                 })
                 .withValueFromStringFunction ([] (const juce::String& s)
                 {
                     auto v = s.retainCharacters ("0123456789.").getFloatValue();
                     return s.containsIgnoreCase ("ms") ? v / 1000.0f : v;
                 });
}

static Attr hz()
{
    return Attr().withStringFromValueFunction ([] (float v, int)
                 {
                     if (v >= 1000.0f) return juce::String (v / 1000.0f, 2) + " kHz";
                     if (v < 10.0f)    return juce::String (v, 2) + " Hz";
                     return juce::String (juce::roundToInt (v)) + " Hz";
                 })
                 .withValueFromStringFunction ([] (const juce::String& s)
                 {
                     auto v = s.retainCharacters ("0123456789.").getFloatValue();
                     return s.containsIgnoreCase ("k") ? v * 1000.0f : v;
                 })
                 .withLabel ("Hz");
}

static Attr ms()
{
    return Attr().withStringFromValueFunction ([] (float v, int) { return juce::String (juce::roundToInt (v)) + " ms"; })
                 .withValueFromStringFunction ([] (const juce::String& s) { return s.retainCharacters ("0123456789.").getFloatValue(); })
                 .withLabel ("ms");
}

static Attr db()
{
    return Attr().withStringFromValueFunction ([] (float v, int) { return juce::String (v, 1) + " dB"; })
                 .withValueFromStringFunction ([] (const juce::String& s) { return s.retainCharacters ("-0123456789.").getFloatValue(); })
                 .withLabel ("dB");
}

static Attr cents()
{
    return Attr().withStringFromValueFunction ([] (float v, int) { return juce::String (juce::roundToInt (v)) + " ct"; })
                 .withValueFromStringFunction ([] (const juce::String& s) { return s.retainCharacters ("-0123456789.").getFloatValue(); });
}

static juce::NormalisableRange<float> skewed (float lo, float hi, float centre)
{
    juce::NormalisableRange<float> r (lo, hi);
    r.setSkewForCentre (centre);
    return r;
}

//==============================================================================
/** Everything added in 0.7.0 lives in its own groups at the end of the layout, so
    existing parameters keep their positions for hosts that care about order. */
static void addVersion07Parameters (juce::AudioProcessorValueTreeState::ParameterLayout& layout)
{
    auto pid = [] (const juce::String& id) { return juce::ParameterID { id, kParamVersion }; };

    // ---- Oscillator D (same parameter set as A-C) ---------------------------
    {
        const int i = 3;
        const juce::String letter = "D";
        auto group = std::make_unique<juce::AudioProcessorParameterGroup> ("oscD", "Osc D", " | ");
        group->addChild (std::make_unique<APB> (pid (ids::osc (i, "on")), "Osc D On", false));
        group->addChild (std::make_unique<APC> (pid (ids::osc (i, "engine")), "Osc D Engine", juce::StringArray { "Wavetable", "Analog" }, 0));
        group->addChild (std::make_unique<APC> (pid (ids::osc (i, "table")), "Osc D Wavetable", oscTableChoiceNames(), 0));
        group->addChild (std::make_unique<APF> (pid (ids::osc (i, "pos")), "Osc D WT Position", juce::NormalisableRange<float> (0.0f, 1.0f), 0.0f, pct()));
        group->addChild (std::make_unique<APF> (pid (ids::osc (i, "fold")), "Osc D Fold", juce::NormalisableRange<float> (0.0f, 1.0f), 0.0f, pct()));
        group->addChild (std::make_unique<APC> (pid (ids::osc (i, "wave")), "Osc D Analog Wave", juce::StringArray { "Sine", "Triangle", "Saw", "Square", "Pulse" }, 2));
        group->addChild (std::make_unique<APF> (pid (ids::osc (i, "pw")), "Osc D Pulse Width", juce::NormalisableRange<float> (0.05f, 0.95f), 0.5f, pct()));
        group->addChild (std::make_unique<API> (pid (ids::osc (i, "unison")), "Osc D Unison", 1, kMaxUnison, 1));
        group->addChild (std::make_unique<APF> (pid (ids::osc (i, "detune")), "Osc D Detune", juce::NormalisableRange<float> (0.0f, 1.0f), 0.25f, pct()));
        group->addChild (std::make_unique<APF> (pid (ids::osc (i, "width")), "Osc D Stereo Width", juce::NormalisableRange<float> (0.0f, 1.0f), 0.7f, pct()));
        group->addChild (std::make_unique<APF> (pid (ids::osc (i, "phase")), "Osc D Phase", juce::NormalisableRange<float> (0.0f, 1.0f), 0.0f,
                                                Attr().withStringFromValueFunction ([] (float v, int) { return juce::String (juce::roundToInt (v * 360.0f)) + juce::String (juce::CharPointer_UTF8 ("\xc2\xb0")); })));
        group->addChild (std::make_unique<APB> (pid (ids::osc (i, "randphase")), "Osc D Random Phase", true));
        group->addChild (std::make_unique<API> (pid (ids::osc (i, "oct")), "Osc D Octave", -3, 3, 0));
        group->addChild (std::make_unique<API> (pid (ids::osc (i, "semi")), "Osc D Semitone", -12, 12, 0));
        group->addChild (std::make_unique<APF> (pid (ids::osc (i, "fine")), "Osc D Fine", juce::NormalisableRange<float> (-100.0f, 100.0f), 0.0f, cents()));
        group->addChild (std::make_unique<APF> (pid (ids::osc (i, "level")), "Osc D Level", juce::NormalisableRange<float> (0.0f, 1.0f), 0.75f, pct()));
        layout.add (std::move (group));
    }

    // ---- Unison blend (all four oscillators), ENV 4, macros 5-8, LFO power --
    {
        auto group = std::make_unique<juce::AudioProcessorParameterGroup> ("v07", "Voice + Modulation (0.7)", " | ");
        for (int i = 0; i < kNumOscs; ++i)
        {
            const auto letter = juce::String::charToString ((juce::juce_wchar) ('A' + i));
            group->addChild (std::make_unique<APF> (pid (ids::osc (i, "blend")), "Osc " + letter + " Unison Blend",
                                                    juce::NormalisableRange<float> (0.0f, 1.0f), 1.0f, pct()));
        }
        const int e = 3;
        group->addChild (std::make_unique<APF> (pid (ids::env (e, "attack")), "Env 4 Attack", skewed (0.0005f, 20.0f, 0.5f), 0.01f, seconds()));
        group->addChild (std::make_unique<APF> (pid (ids::env (e, "decay")), "Env 4 Decay", skewed (0.001f, 20.0f, 0.8f), 0.6f, seconds()));
        group->addChild (std::make_unique<APF> (pid (ids::env (e, "sustain")), "Env 4 Sustain", juce::NormalisableRange<float> (0.0f, 1.0f), 0.0f, pct()));
        group->addChild (std::make_unique<APF> (pid (ids::env (e, "release")), "Env 4 Release", skewed (0.001f, 30.0f, 1.0f), 0.4f, seconds()));
        group->addChild (std::make_unique<APF> (pid (ids::env (e, "curve")), "Env 4 Curve", juce::NormalisableRange<float> (-1.0f, 1.0f), 0.0f, bipolarPct()));

        const char* names[] = { "Character", "Width", "Punch", "Air" };
        for (int m = 4; m < kNumMacros; ++m)
            group->addChild (std::make_unique<APF> (pid (ids::macro (m)), juce::String ("Macro ") + juce::String (m + 1) + " " + names[m - 4],
                                                    juce::NormalisableRange<float> (0.0f, 1.0f), 0.0f, pct()));
        for (int l = 0; l < kNumLfos; ++l)
            group->addChild (std::make_unique<APB> (pid (ids::lfo (l, "on")), "LFO " + juce::String (l + 1) + " On", false));

        group->addChild (std::make_unique<APF> (pid (ids::velSens), "Velocity Sensitivity", juce::NormalisableRange<float> (0.0f, 1.0f), 0.0f, pct()));
        group->addChild (std::make_unique<APF> (pid (ids::masterPan), "Master Pan", juce::NormalisableRange<float> (-1.0f, 1.0f), 0.0f, bipolarPct()));
        group->addChild (std::make_unique<APF> (pid (ids::rndRate), "Random Rate", skewed (0.05f, 30.0f, 2.0f), 2.0f, hz()));
        group->addChild (std::make_unique<APF> (pid (ids::rndSmooth), "Random Smooth", juce::NormalisableRange<float> (0.0f, 1.0f), 0.5f, pct()));
        group->addChild (std::make_unique<APB> (pid (ids::rndSync), "Random Sync", false));
        group->addChild (std::make_unique<APC> (pid (ids::rndDiv), "Random Division", lfoDivisionNames(), 5));
        layout.add (std::move (group));
    }

    // ---- Step sequencer -----------------------------------------------------
    {
        auto group = std::make_unique<juce::AudioProcessorParameterGroup> ("step", "Step Sequencer", " | ");
        group->addChild (std::make_unique<APB> (pid (ids::stepOn), "Step On", false));
        group->addChild (std::make_unique<APC> (pid (ids::stepMode), "Step Mode", juce::StringArray { "Modulate", "Trigger" }, 0));
        group->addChild (std::make_unique<APC> (pid (ids::stepRate), "Step Rate", stepRateNames(), 3));
        group->addChild (std::make_unique<API> (pid (ids::stepLength), "Step Length", 1, kNumSteps, 16));
        group->addChild (std::make_unique<APF> (pid (ids::stepSwing), "Step Swing", juce::NormalisableRange<float> (0.0f, 0.75f), 0.0f, pct()));
        group->addChild (std::make_unique<APF> (pid (ids::stepSmooth), "Step Smooth", juce::NormalisableRange<float> (0.0f, 1.0f), 0.0f, pct()));
        for (int st = 0; st < kNumSteps; ++st)
        {
            const auto n = juce::String (st + 1);
            group->addChild (std::make_unique<APF> (pid (ids::step (st, "lvl")), "Step " + n + " Level", juce::NormalisableRange<float> (0.0f, 1.0f), st % 4 == 0 ? 1.0f : 0.6f, pct()));
            group->addChild (std::make_unique<API> (pid (ids::step (st, "rat")), "Step " + n + " Ratchet", 1, 4, 1));
            group->addChild (std::make_unique<APF> (pid (ids::step (st, "len")), "Step " + n + " Gate", juce::NormalisableRange<float> (0.05f, 1.0f), 0.5f, pct()));
            group->addChild (std::make_unique<API> (pid (ids::step (st, "pitch")), "Step " + n + " Pitch", -24, 24, 0));
        }
        layout.add (std::move (group));
    }

    // ---- Sampler ------------------------------------------------------------
    {
        auto group = std::make_unique<juce::AudioProcessorParameterGroup> ("sampler", "Sampler", " | ");
        group->addChild (std::make_unique<APB> (pid (ids::smpOn), "Sampler On", false));
        group->addChild (std::make_unique<APC> (pid (ids::smpSample), "Sampler Sample", samplerSampleNames(), 0));
        group->addChild (std::make_unique<APF> (pid (ids::smpLevel), "Sampler Level", juce::NormalisableRange<float> (0.0f, 1.0f), 0.75f, pct()));
        group->addChild (std::make_unique<API> (pid (ids::smpTune), "Sampler Tune", -36, 36, 0));
        group->addChild (std::make_unique<APF> (pid (ids::smpFine), "Sampler Fine", juce::NormalisableRange<float> (-100.0f, 100.0f), 0.0f, cents()));
        group->addChild (std::make_unique<APF> (pid (ids::smpStart), "Sampler Start", juce::NormalisableRange<float> (0.0f, 0.95f), 0.0f, pct()));
        group->addChild (std::make_unique<APB> (pid (ids::smpLoop), "Sampler Loop", false));
        group->addChild (std::make_unique<APF> (pid (ids::smpLoopStart), "Sampler Loop Start", juce::NormalisableRange<float> (0.0f, 0.95f), 0.1f, pct()));
        group->addChild (std::make_unique<APF> (pid (ids::smpLoopEnd), "Sampler Loop End", juce::NormalisableRange<float> (0.05f, 1.0f), 1.0f, pct()));
        group->addChild (std::make_unique<APB> (pid (ids::smpReverse), "Sampler Reverse", false));
        group->addChild (std::make_unique<APB> (pid (ids::smpKeytrack), "Sampler Key Track", true));
        layout.add (std::move (group));
    }
}

//==============================================================================
/** 0.8.0: oscillator WARP (sync / FM / AM / phase warps), MPE, quality. Appended after everything else. */
/** 1.0: per-segment envelope curves, drawable LFOs, a detailed multiband. Appended, defaults = old sound. */
/** 2.2.2: stereo SPREAD (decorrelated width from the centre). Appended after everything else. */
static void addVersion22Parameters (juce::AudioProcessorValueTreeState::ParameterLayout& layout)
{
    auto g = std::make_unique<juce::AudioProcessorParameterGroup> ("v22", "2.2", "|");
    g->addChild (std::make_unique<juce::AudioParameterFloat> (juce::ParameterID { fxids::stereoSpread, 1 }, "Stereo Spread",
                     juce::NormalisableRange<float> (0.0f, 1.0f), 0.0f,
                     juce::AudioParameterFloatAttributes().withStringFromValueFunction ([] (float v, int) { return juce::String (juce::roundToInt (v * 100.0f)) + "%"; })));
    layout.add (std::move (g));

    // 2.3.0: Hyper / Dimension
    auto pct = juce::AudioParameterFloatAttributes().withStringFromValueFunction ([] (float v, int) { return juce::String (juce::roundToInt (v * 100.0f)) + "%"; });
    auto h = std::make_unique<juce::AudioProcessorParameterGroup> ("v23", "2.3", "|");
    h->addChild (std::make_unique<juce::AudioParameterBool> (juce::ParameterID { fxids::hyperOn, 1 }, "Hyper On", false));
    h->addChild (std::make_unique<juce::AudioParameterFloat> (juce::ParameterID { fxids::hyperRate, 1 }, "Hyper Rate", juce::NormalisableRange<float> (0.0f, 1.0f), 0.25f, pct));
    h->addChild (std::make_unique<juce::AudioParameterFloat> (juce::ParameterID { fxids::hyperDetune, 1 }, "Hyper Detune", juce::NormalisableRange<float> (0.0f, 1.0f), 0.25f, pct));
    h->addChild (std::make_unique<juce::AudioParameterInt> (juce::ParameterID { fxids::hyperVoices, 1 }, "Hyper Voices", 2, 7, 4));
    h->addChild (std::make_unique<juce::AudioParameterFloat> (juce::ParameterID { fxids::hyperMix, 1 }, "Hyper Mix", juce::NormalisableRange<float> (0.0f, 1.0f), 0.5f, pct));
    h->addChild (std::make_unique<juce::AudioParameterFloat> (juce::ParameterID { fxids::dimSize, 1 }, "Dimension Size", juce::NormalisableRange<float> (0.0f, 1.0f), 0.5f, pct));
    h->addChild (std::make_unique<juce::AudioParameterFloat> (juce::ParameterID { fxids::dimMix, 1 }, "Dimension Mix", juce::NormalisableRange<float> (0.0f, 1.0f), 0.0f, pct));
    // 2.3.0: per-source filter routing (Serum-style): off = straight past the filters
    for (int i = 0; i < kNumOscs; ++i)
        h->addChild (std::make_unique<juce::AudioParameterBool> (juce::ParameterID { ids::osc (i, "filtered"), 1 },
                         "Osc " + juce::String::charToString ((juce::juce_wchar) ('A' + i)) + " Through Filter", true));
    h->addChild (std::make_unique<juce::AudioParameterBool> (juce::ParameterID { "sub_filtered", 1 }, "Sub Through Filter", true));
    h->addChild (std::make_unique<juce::AudioParameterBool> (juce::ParameterID { "noise_filtered", 1 }, "Noise Through Filter", true));
    layout.add (std::move (h));
}

static void addVersion13Parameters (juce::AudioProcessorValueTreeState::ParameterLayout& layout)
{
    // 1.3 parametric EQ: on / type for all 8 bands, Q for the shelves, freq / gain / Q for bands 4-8
    auto pid = [] (const juce::String& id) { return juce::ParameterID { id, kParamVersion }; };
    using namespace fxids;
    auto qAttr = Attr().withStringFromValueFunction ([] (float v, int) { return juce::String (v, 2); });
    auto group = std::make_unique<juce::AudioProcessorParameterGroup> ("peq", "Parametric EQ", " | ");
    static const float defFreq[eq::kBands] = { 120, 1000, 6000, 60, 250, 800, 2500, 10000 };
    for (int b = 0; b < eq::kBands; ++b)
    {
        const juce::String n = "EQ Band " + juce::String (b + 1);
        group->addChild (std::make_unique<APB> (pid (eqBand (b, "on")), n + " On", b < 3));
        group->addChild (std::make_unique<APC> (pid (eqBand (b, "type")), n + " Type", eq::typeNames(), b == 0 ? (int) eq::LowShelf : b == 2 ? (int) eq::HighShelf : (int) eq::Bell));
        if (b == 0 || b == 2)
            group->addChild (std::make_unique<APF> (pid (eqBand (b, "q")), n + " Q", skewed (0.1f, 18.0f, 1.0f), 0.7071f, qAttr));
        if (b >= 3)
        {
            group->addChild (std::make_unique<APF> (pid (eqBand (b, "freq")), n + " Freq", skewed (20.0f, 20000.0f, 640.0f), defFreq[b], hz()));
            group->addChild (std::make_unique<APF> (pid (eqBand (b, "gain")), n + " Gain", juce::NormalisableRange<float> (-24.0f, 24.0f), 0.0f, db()));
            group->addChild (std::make_unique<APF> (pid (eqBand (b, "q")), n + " Q", skewed (0.1f, 18.0f, 1.0f), 1.0f, qAttr));
        }
    }
    layout.add (std::move (group));
}

static void addVersion10Parameters (juce::AudioProcessorValueTreeState::ParameterLayout& layout)
{
    auto pid = [] (const juce::String& id) { return juce::ParameterID { id, kParamVersion }; };
    {
        auto group = std::make_unique<juce::AudioProcessorParameterGroup> ("envcurves", "Envelope Curves", " | ");
        static const char* seg[3] = { "a_curve", "d_curve", "r_curve" };
        static const char* segName[3] = { "Attack", "Decay", "Release" };
        for (int e = 0; e < kNumEnvs; ++e)
            for (int k = 0; k < 3; ++k)
                group->addChild (std::make_unique<APF> (pid (ids::env (e, seg[k])), "Env " + juce::String (e + 1) + " " + segName[k] + " Curve",
                                                        juce::NormalisableRange<float> (-1.0f, 1.0f), 0.0f, bipolarPct()));
        layout.add (std::move (group));
    }
    {
        auto group = std::make_unique<juce::AudioProcessorParameterGroup> ("lfodraw", "LFO Custom Shapes", " | ");
        for (int l = 0; l < kNumLfos; ++l)
            for (int k = 0; k < kLfoPoints; ++k)
            {
                const float def = (float) std::sin (juce::MathConstants<double>::twoPi * k / kLfoPoints);   // starts as a sine
                group->addChild (std::make_unique<APF> (pid (ids::lfoPoint (l, k)), "LFO " + juce::String (l + 1) + " Point " + juce::String (k + 1),
                                                        juce::NormalisableRange<float> (-1.0f, 1.0f), def, bipolarPct()));
            }
        layout.add (std::move (group));
    }
    {
        using namespace fxids;
        auto db = Attr().withStringFromValueFunction ([] (float v, int) { return (v > 0.05f ? "+" : "") + juce::String (v, 1) + " dB"; });
        auto hz = Attr().withStringFromValueFunction ([] (float v, int) { return v >= 1000.0f ? juce::String (v / 1000.0f, 2) + " kHz" : juce::String (juce::roundToInt (v)) + " Hz"; });
        auto ratio = Attr().withStringFromValueFunction ([] (float v, int) { return juce::String (v, 1) + ":1"; });
        auto upr = Attr().withStringFromValueFunction ([] (float v, int) { return juce::String (1.0f / juce::jmax (0.01f, 1.0f - v), 1) + ":1"; });
        auto skew = [] (float lo, float hi, float c) { juce::NormalisableRange<float> r (lo, hi); r.setSkewForCentre (c); return r; };
        auto group = std::make_unique<juce::AudioProcessorParameterGroup> ("mbdetail", "Multiband Bands", " | ");
        group->addChild (std::make_unique<APF> (pid (mbLowX), "Multiband Low/Mid Split", skew (40.0f, 1000.0f, 200.0f), 150.0f, hz));
        group->addChild (std::make_unique<APF> (pid (mbHighX), "Multiband Mid/High Split", skew (800.0f, 12000.0f, 3000.0f), 2500.0f, hz));
        static const char* bandName[3] = { "Low", "Mid", "High" };
        for (int b = 0; b < 3; ++b)
        {
            const juce::String n = juce::String ("Multiband ") + bandName[b];
            group->addChild (std::make_unique<APF> (pid (mbBand (b, "gain")), n + " Gain", juce::NormalisableRange<float> (-18.0f, 18.0f), 0.0f, db));
            group->addChild (std::make_unique<APF> (pid (mbBand (b, "dthr")), n + " Down Threshold", juce::NormalisableRange<float> (-60.0f, 0.0f), -24.0f, db));
            group->addChild (std::make_unique<APF> (pid (mbBand (b, "dratio")), n + " Down Ratio", skew (1.0f, 20.0f, 4.0f), 4.0f, ratio));
            group->addChild (std::make_unique<APF> (pid (mbBand (b, "uthr")), n + " Up Threshold", juce::NormalisableRange<float> (-80.0f, -10.0f), -40.0f, db));
            group->addChild (std::make_unique<APF> (pid (mbBand (b, "uamt")), n + " Up Ratio", juce::NormalisableRange<float> (0.0f, 0.9f), 0.66f, upr));
        }
        layout.add (std::move (group));
    }
}

static void addVersion08Parameters (juce::AudioProcessorValueTreeState::ParameterLayout& layout)
{
    auto pid = [] (const juce::String& id) { return juce::ParameterID { id, kParamVersion }; };
    {
        auto group = std::make_unique<juce::AudioProcessorParameterGroup> ("warp", "Oscillator Warp", " | ");
        for (int i = 0; i < kNumOscs; ++i)
        {
            const auto letter = juce::String::charToString ((juce::juce_wchar) ('A' + i));
            group->addChild (std::make_unique<APC> (pid (ids::osc (i, "warp")), "Osc " + letter + " Warp Mode", warpModeNames(), 0));
            group->addChild (std::make_unique<APF> (pid (ids::osc (i, "warp_amt")), "Osc " + letter + " Warp Amount",
                                                    juce::NormalisableRange<float> (0.0f, 1.0f), 0.0f, pct()));
            juce::StringArray srcs;
            for (int s = 0; s < kNumOscs; ++s) srcs.add ("Osc " + juce::String::charToString ((juce::juce_wchar) ('A' + s)));
            group->addChild (std::make_unique<APC> (pid (ids::osc (i, "warp_src")), "Osc " + letter + " Warp Source", srcs, i == 0 ? 1 : 0));
        }
        layout.add (std::move (group));
    }
    {
        auto group = std::make_unique<juce::AudioProcessorParameterGroup> ("v08", "MPE + Quality", " | ");
        group->addChild (std::make_unique<APB> (pid (ids::mpeOn), "MPE", false));
        group->addChild (std::make_unique<API> (pid (ids::mpeBend), "MPE Bend Range", 1, 96, 48));
        group->addChild (std::make_unique<APC> (pid (ids::quality), "Quality", qualityNames(), 1));
        group->addChild (std::make_unique<APB> (pid (ids::qualityRender), "HQ When Rendering", false));
        layout.add (std::move (group));
    }
}

juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout()
{
    juce::AudioProcessorValueTreeState::ParameterLayout layout;
    auto pid = [] (const juce::String& id) { return juce::ParameterID { id, kParamVersion }; };

    // ---- Oscillators A-C (D is appended in addVersion07Parameters) --------
    for (int i = 0; i < 3; ++i)
    {
        const auto letter = juce::String::charToString ((juce::juce_wchar) ('A' + i));
        auto group = std::make_unique<juce::AudioProcessorParameterGroup> ("osc" + letter, "Osc " + letter, " | ");
        const bool defaultOn = (i == 0);

        group->addChild (std::make_unique<APB> (pid (ids::osc (i, "on")), "Osc " + letter + " On", defaultOn));
        group->addChild (std::make_unique<APC> (pid (ids::osc (i, "engine")), "Osc " + letter + " Engine",
                                                juce::StringArray { "Wavetable", "Analog" }, i == 2 ? 1 : 0));
        group->addChild (std::make_unique<APC> (pid (ids::osc (i, "table")), "Osc " + letter + " Wavetable", oscTableChoiceNames(), 0));
        group->addChild (std::make_unique<APF> (pid (ids::osc (i, "pos")), "Osc " + letter + " WT Position",
                                                juce::NormalisableRange<float> (0.0f, 1.0f), 0.0f, pct()));
        group->addChild (std::make_unique<APF> (pid (ids::osc (i, "fold")), "Osc " + letter + " Fold",
                                                juce::NormalisableRange<float> (0.0f, 1.0f), 0.0f, pct()));
        group->addChild (std::make_unique<APC> (pid (ids::osc (i, "wave")), "Osc " + letter + " Analog Wave",
                                                juce::StringArray { "Sine", "Triangle", "Saw", "Square", "Pulse" }, 2));
        group->addChild (std::make_unique<APF> (pid (ids::osc (i, "pw")), "Osc " + letter + " Pulse Width",
                                                juce::NormalisableRange<float> (0.05f, 0.95f), 0.5f, pct()));
        group->addChild (std::make_unique<API> (pid (ids::osc (i, "unison")), "Osc " + letter + " Unison", 1, kMaxUnison, 1));
        group->addChild (std::make_unique<APF> (pid (ids::osc (i, "detune")), "Osc " + letter + " Detune",
                                                juce::NormalisableRange<float> (0.0f, 1.0f), 0.25f, pct()));
        group->addChild (std::make_unique<APF> (pid (ids::osc (i, "width")), "Osc " + letter + " Stereo Width",
                                                juce::NormalisableRange<float> (0.0f, 1.0f), 0.7f, pct()));
        group->addChild (std::make_unique<APF> (pid (ids::osc (i, "phase")), "Osc " + letter + " Phase",
                                                juce::NormalisableRange<float> (0.0f, 1.0f), 0.0f,
                                                Attr().withStringFromValueFunction ([] (float v, int) { return juce::String (juce::roundToInt (v * 360.0f)) + juce::String (juce::CharPointer_UTF8 ("\xc2\xb0")); })));
        group->addChild (std::make_unique<APB> (pid (ids::osc (i, "randphase")), "Osc " + letter + " Random Phase", true));
        group->addChild (std::make_unique<API> (pid (ids::osc (i, "oct")), "Osc " + letter + " Octave", -3, 3, 0));
        group->addChild (std::make_unique<API> (pid (ids::osc (i, "semi")), "Osc " + letter + " Semitone", -12, 12, 0));
        group->addChild (std::make_unique<APF> (pid (ids::osc (i, "fine")), "Osc " + letter + " Fine",
                                                juce::NormalisableRange<float> (-100.0f, 100.0f), 0.0f, cents()));
        group->addChild (std::make_unique<APF> (pid (ids::osc (i, "level")), "Osc " + letter + " Level",
                                                juce::NormalisableRange<float> (0.0f, 1.0f), 0.75f, pct()));
        layout.add (std::move (group));
    }

    // ---- Sub / Noise --------------------------------------------------------
    {
        auto group = std::make_unique<juce::AudioProcessorParameterGroup> ("subnoise", "Sub / Noise", " | ");
        group->addChild (std::make_unique<APB> (pid (ids::subOn), "Sub On", false));
        group->addChild (std::make_unique<APC> (pid (ids::subMode), "Sub Mode", subModeNames(), 0));
        group->addChild (std::make_unique<APF> (pid (ids::subLevel), "Sub Level", juce::NormalisableRange<float> (0.0f, 1.0f), 0.5f, pct()));
        group->addChild (std::make_unique<APB> (pid (ids::noiseOn), "Noise On", false));
        group->addChild (std::make_unique<APC> (pid (ids::noiseType), "Noise Type", juce::StringArray { "White", "Pink", "Bright", "Dark" }, 0));
        group->addChild (std::make_unique<APF> (pid (ids::noiseLevel), "Noise Level", juce::NormalisableRange<float> (0.0f, 1.0f), 0.25f, pct()));
        layout.add (std::move (group));
    }

    // ---- Filters ------------------------------------------------------------
    for (int i = 0; i < 2; ++i)
    {
        const auto n = juce::String (i + 1);
        auto group = std::make_unique<juce::AudioProcessorParameterGroup> ("filter" + n, "Filter " + n, " | ");
        group->addChild (std::make_unique<APC> (pid (ids::filt (i, "type")), "Filter " + n + " Type", filterTypeNames(), i == 0 ? 1 : 0));
        group->addChild (std::make_unique<APF> (pid (ids::filt (i, "cutoff")), "Filter " + n + " Cutoff",
                                                skewed (20.0f, 20000.0f, 1000.0f), i == 0 ? 12000.0f : 2000.0f, hz()));
        group->addChild (std::make_unique<APF> (pid (ids::filt (i, "res")), "Filter " + n + " Resonance",
                                                juce::NormalisableRange<float> (0.0f, 1.0f), 0.15f, pct()));
        group->addChild (std::make_unique<APF> (pid (ids::filt (i, "drive")), "Filter " + n + " Drive",
                                                juce::NormalisableRange<float> (0.0f, 1.0f), 0.0f, pct()));
        group->addChild (std::make_unique<APF> (pid (ids::filt (i, "mix")), "Filter " + n + " Mix",
                                                juce::NormalisableRange<float> (0.0f, 1.0f), 1.0f, pct()));
        group->addChild (std::make_unique<APF> (pid (ids::filt (i, "keytrack")), "Filter " + n + " Key Track",
                                                juce::NormalisableRange<float> (0.0f, 1.0f), 0.0f, pct()));
        layout.add (std::move (group));
    }
    layout.add (std::make_unique<APC> (pid (ids::filterRouting), "Filter Routing", juce::StringArray { "Serial", "Parallel" }, 0));

    // ---- Envelopes 1-3 (ENV 4 is appended in addVersion07Parameters) -------
    for (int i = 0; i < 3; ++i)
    {
        const auto n = juce::String (i + 1);
        auto group = std::make_unique<juce::AudioProcessorParameterGroup> ("env" + n, "Env " + n, " | ");
        const bool amp = (i == 0);
        group->addChild (std::make_unique<APF> (pid (ids::env (i, "attack")), "Env " + n + " Attack",
                                                skewed (0.0005f, 20.0f, 0.5f), amp ? 0.005f : 0.01f, seconds()));
        group->addChild (std::make_unique<APF> (pid (ids::env (i, "decay")), "Env " + n + " Decay",
                                                skewed (0.001f, 20.0f, 0.8f), amp ? 0.4f : 0.6f, seconds()));
        group->addChild (std::make_unique<APF> (pid (ids::env (i, "sustain")), "Env " + n + " Sustain",
                                                juce::NormalisableRange<float> (0.0f, 1.0f), amp ? 0.8f : 0.0f, pct()));
        group->addChild (std::make_unique<APF> (pid (ids::env (i, "release")), "Env " + n + " Release",
                                                skewed (0.001f, 30.0f, 1.0f), amp ? 0.25f : 0.4f, seconds()));
        group->addChild (std::make_unique<APF> (pid (ids::env (i, "curve")), "Env " + n + " Curve",
                                                juce::NormalisableRange<float> (-1.0f, 1.0f), 0.0f, bipolarPct()));
        layout.add (std::move (group));
    }

    // ---- LFOs ---------------------------------------------------------------
    for (int i = 0; i < kNumLfos; ++i)
    {
        const auto n = juce::String (i + 1);
        auto group = std::make_unique<juce::AudioProcessorParameterGroup> ("lfo" + n, "LFO " + n, " | ");
        group->addChild (std::make_unique<APC> (pid (ids::lfo (i, "shape")), "LFO " + n + " Shape",
                                                juce::StringArray { "Sine", "Square", "Triangle", "Random", "Saw Up", "Saw Down", "Custom" }, 0));
        group->addChild (std::make_unique<APF> (pid (ids::lfo (i, "rate")), "LFO " + n + " Rate",
                                                skewed (0.01f, 30.0f, 2.0f), 1.0f, hz()));
        group->addChild (std::make_unique<APB> (pid (ids::lfo (i, "sync")), "LFO " + n + " Sync", false));
        group->addChild (std::make_unique<APC> (pid (ids::lfo (i, "div")), "LFO " + n + " Division", lfoDivisionNames(), 4));
        group->addChild (std::make_unique<APF> (pid (ids::lfo (i, "depth")), "LFO " + n + " Depth",
                                                juce::NormalisableRange<float> (0.0f, 1.0f), 1.0f, pct()));
        group->addChild (std::make_unique<APF> (pid (ids::lfo (i, "phase")), "LFO " + n + " Phase",
                                                juce::NormalisableRange<float> (0.0f, 1.0f), 0.0f,
                                                Attr().withStringFromValueFunction ([] (float v, int) { return juce::String (juce::roundToInt (v * 360.0f)) + juce::String (juce::CharPointer_UTF8 ("\xc2\xb0")); })));
        group->addChild (std::make_unique<APF> (pid (ids::lfo (i, "smooth")), "LFO " + n + " Smooth",
                                                juce::NormalisableRange<float> (0.0f, 1.0f), 0.0f, pct()));
        layout.add (std::move (group));
    }

    // ---- Modulation matrix --------------------------------------------------
    {
        auto group = std::make_unique<juce::AudioProcessorParameterGroup> ("modmatrix", "Mod Matrix", " | ");
        for (int i = 0; i < kNumModSlots; ++i)
        {
            const auto n = juce::String (i + 1);
            group->addChild (std::make_unique<APC> (pid (ids::mod (i, "src")), "Mod " + n + " Source", modSourceNames(), 0));
            group->addChild (std::make_unique<APC> (pid (ids::mod (i, "dst")), "Mod " + n + " Destination", modDestNames(), 0));
            group->addChild (std::make_unique<APF> (pid (ids::mod (i, "amt")), "Mod " + n + " Amount",
                                                    juce::NormalisableRange<float> (-1.0f, 1.0f), 0.0f, bipolarPct()));
        }
        layout.add (std::move (group));
    }

    // ---- Macros -------------------------------------------------------------
    {
        const char* names[] = { "Tone", "Movement", "Texture", "Space" };
        auto group = std::make_unique<juce::AudioProcessorParameterGroup> ("macros", "Macros", " | ");
        for (int i = 0; i < 4; ++i)
            group->addChild (std::make_unique<APF> (pid (ids::macro (i)), juce::String ("Macro ") + juce::String (i + 1) + " " + names[i],
                                                    juce::NormalisableRange<float> (0.0f, 1.0f), 0.0f, pct()));
        layout.add (std::move (group));
    }

    // ---- Effects ------------------------------------------------------------
    {
        auto group = std::make_unique<juce::AudioProcessorParameterGroup> ("fx", "Effects", " | ");
        group->addChild (std::make_unique<APB> (pid (ids::satOn), "Saturation On", true));
        group->addChild (std::make_unique<APF> (pid (ids::satDrive), "Saturation Drive", juce::NormalisableRange<float> (0.0f, 1.0f), 0.2f, pct()));
        group->addChild (std::make_unique<APF> (pid (ids::satMix), "Saturation Mix", juce::NormalisableRange<float> (0.0f, 1.0f), 1.0f, pct()));

        group->addChild (std::make_unique<APB> (pid (ids::choOn), "Chorus On", false));
        group->addChild (std::make_unique<APF> (pid (ids::choRate), "Chorus Rate", skewed (0.05f, 5.0f, 0.8f), 0.6f, hz()));
        group->addChild (std::make_unique<APF> (pid (ids::choDepth), "Chorus Depth", juce::NormalisableRange<float> (0.0f, 1.0f), 0.3f, pct()));
        group->addChild (std::make_unique<APF> (pid (ids::choMix), "Chorus Mix", juce::NormalisableRange<float> (0.0f, 1.0f), 0.4f, pct()));

        group->addChild (std::make_unique<APB> (pid (ids::dlyOn), "Delay On", false));
        group->addChild (std::make_unique<APC> (pid (ids::dlyDiv), "Delay Time", delayDivisionNames(), 3));
        group->addChild (std::make_unique<APF> (pid (ids::dlyFeedback), "Delay Feedback", juce::NormalisableRange<float> (0.0f, 0.95f), 0.35f, pct()));
        group->addChild (std::make_unique<APF> (pid (ids::dlyMix), "Delay Mix", juce::NormalisableRange<float> (0.0f, 1.0f), 0.25f, pct()));
        group->addChild (std::make_unique<APB> (pid (ids::dlyPingPong), "Delay Ping-Pong", true));
        group->addChild (std::make_unique<APF> (pid (ids::dlyTone), "Delay Tone", juce::NormalisableRange<float> (0.0f, 1.0f), 0.6f, pct()));

        group->addChild (std::make_unique<APB> (pid (ids::revOn), "Reverb On", false));
        group->addChild (std::make_unique<APF> (pid (ids::revSize), "Reverb Size", juce::NormalisableRange<float> (0.0f, 1.0f), 0.7f, pct()));
        group->addChild (std::make_unique<APF> (pid (ids::revDamp), "Reverb Damping", juce::NormalisableRange<float> (0.0f, 1.0f), 0.4f, pct()));
        group->addChild (std::make_unique<APF> (pid (ids::revWidth), "Reverb Width", juce::NormalisableRange<float> (0.0f, 1.0f), 1.0f, pct()));
        group->addChild (std::make_unique<APF> (pid (ids::revMix), "Reverb Mix", juce::NormalisableRange<float> (0.0f, 1.0f), 0.3f, pct()));
        group->addChild (std::make_unique<APF> (pid (ids::revPredelay), "Reverb Pre-Delay", juce::NormalisableRange<float> (0.0f, 250.0f, 0.0f, 0.6f), 18.0f, ms()));

        group->addChild (std::make_unique<APB> (pid (ids::limOn), "Limiter On", true));
        group->addChild (std::make_unique<APF> (pid (ids::limCeiling), "Limiter Ceiling", juce::NormalisableRange<float> (-12.0f, 0.0f), -0.3f, db()));
        layout.add (std::move (group));
    }

    // ---- Global -------------------------------------------------------------
    {
        auto group = std::make_unique<juce::AudioProcessorParameterGroup> ("global", "Global", " | ");
        group->addChild (std::make_unique<API> (pid (ids::voices), "Voices", 1, kMaxVoices, 8));
        group->addChild (std::make_unique<API> (pid (ids::bendRange), "Bend Range", 0, 24, 2));
        group->addChild (std::make_unique<APF> (pid (ids::glide), "Glide", skewed (0.0f, 2000.0f, 200.0f), 0.0f, ms()));
        group->addChild (std::make_unique<APC> (pid (ids::voiceMode), "Voice Mode", juce::StringArray { "Poly", "Legato", "Mono" }, 0));
        group->addChild (std::make_unique<APF> (pid (ids::masterTune), "Master Tune", juce::NormalisableRange<float> (-100.0f, 100.0f), 0.0f, cents()));
        group->addChild (std::make_unique<APF> (pid (ids::master), "Master Volume", juce::NormalisableRange<float> (-60.0f, 6.0f, 0.0f, 2.5f), -6.0f, db()));
        group->addChild (std::make_unique<APC> (pid (ids::engineMode), "Engine", juce::StringArray { "Classic 1.0", "Divine 2.0", "Divine 3.0", "Divine 4.0", "Divine 5.0" }, 4));
        group->addChild (std::make_unique<APF> (pid (ids::analog), "Analog Drift", juce::NormalisableRange<float> (0.0f, 1.0f), 0.3f, pct()));
        layout.add (std::move (group));
    }

    addSoulParameters (layout);
    addFxRackParameters (layout);
    addArpParameters (layout);
    addVersion07Parameters (layout);
    addVersion08Parameters (layout);
    addVersion10Parameters (layout);
    addVersion13Parameters (layout);
    addVersion22Parameters (layout);
    return layout;
}

//==============================================================================
void applyPre07Defaults (const juce::XmlElement& params, const char* tag, const char* idAttr, juce::AudioProcessorValueTreeState& apvts)
{
    bool hasLfoPower = false;
    for (auto* e : params.getChildWithTagNameIterator (tag))
        if (e->getStringAttribute (idAttr) == ids::lfo (0, "on")) { hasLfoPower = true; break; }
    if (hasLfoPower) return;
    for (int i = 0; i < kNumLfos; ++i)
        if (auto* p = apvts.getParameter (ids::lfo (i, "on")))
            p->setValueNotifyingHost (1.0f);
}

//==============================================================================
juce::String helpTextFor (const juce::String& id)
{
    auto has = [&id] (const char* s) { return id.endsWith (s); };

    if (id.startsWith ("osc"))
    {
        if (has ("_warp"))      return "Warp: reshapes this oscillator. SYNC hard-syncs it to the source oscillator (WARP sweeps the pitch for classic sync leads). FM phase-modulates it from the source (WARP = depth). AM multiplies it by the source (ring mod at 100%). BEND +/-, PWM, PHASE DIST and MIRROR bend the waveform's phase for new harmonics from any table.";
        if (has ("_warp_amt"))  return "Warp Amount: how hard the warp mode works. Modulate it (matrix: Osc Warp) for sync sweeps, FM growls and moving phase distortion.";
        if (has ("_warp_src"))  return "Warp Source: the oscillator that drives SYNC, FM and AM. It can be switched off (silent) and still act as the modulator.";
        if (has ("_pos"))       return "Wavetable Position: scans through the frames of the selected wavetable. Modulate it for evolving, animated tones.";
        if (has ("_table"))     return "Wavetable: picks the set of waveforms this oscillator scans through.";
        if (has ("_fold"))      return "Fold: wavefolds the oscillator, adding bright harmonics. Small amounts add bite; large amounts get metallic.";
        if (has ("_unison"))    return "Unison: stacks several detuned copies of this oscillator for a thicker, wider sound.";
        if (has ("_detune"))    return "Detune: how far apart the unison voices are tuned. Higher values sound wider and more chorused.";
        if (has ("_width"))     return "Stereo Width: spreads the unison voices across the stereo field.";
        if (has ("_level"))     return "Level: how loud this oscillator is in the mix.";
        if (has ("_oct"))       return "Octave: shifts this oscillator up or down in whole octaves.";
        if (has ("_semi"))      return "Semitone: transposes this oscillator in semitones. Try +7 for a fifth.";
        if (has ("_fine"))      return "Fine: small pitch offset in cents for subtle beating against other oscillators.";
        if (has ("_pw"))        return "Pulse Width: changes the shape of square/pulse waves. Move it for classic PWM movement.";
        if (has ("_phase"))     return "Phase: where in its cycle the waveform starts on each note. Affects punch on bass sounds.";
        if (has ("_randphase")) return "Random Phase: starts each note at a random point. Natural for pads, turn off for tight bass.";
        if (has ("_engine"))    return "Engine: choose Wavetable (scannable waveforms) or Analog (classic sine/triangle/saw/square/pulse).";
        if (has ("_wave"))      return "Analog Wave: the classic waveform this oscillator generates.";
        if (has ("_on"))        return "Turns this oscillator on or off.";
        if (has ("_blend"))     return "Unison Blend: level of the outer unison voices against the centre. 100% = all equal (widest); lower keeps the centre focused and the spread as a halo.";
    }
    if (id.startsWith ("filter"))
    {
        if (has ("_cutoff"))   return "Controls which frequencies pass through the filter. Lower values generally create darker sounds.";
        if (has ("_res"))      return "Resonance: boosts frequencies around the cutoff. High values whistle and sing.";
        if (has ("_drive"))    return "Drive: pushes the filter input for warmth and grit.";
        if (has ("_mix"))      return "Mix: blends the filtered signal with the unfiltered signal.";
        if (has ("_keytrack")) return "Key Track: makes the cutoff follow the notes you play, so high notes stay bright.";
        if (has ("_type"))     return "Filter Type: MG Low 24 is a warm 4-pole ladder; Low/High Pass 12 and 24, Band Pass, Notch and Peak are state-variable shapes. Comb + / Comb - ring at the cutoff pitch (bright or hollow). Formant sweeps through vowels as you move the cutoff.";
    }
    if (id == ids::mpeOn)         return "MPE: per-note pitch bend, pressure and slide from MPE controllers (Roli, Linnstrument, Push 3, Osmose...). Notes on channels 2-16 bend on their own; pressure and slide are mod sources (MPE Pressure / MPE Slide).";
    if (id == ids::mpeBend)       return "MPE Bend Range: semitones of per-note pitch bend (most MPE controllers send 48).";
    if (id == ids::quality)       return "Quality: ECO caps unison at 4 voices for lighter CPU while writing. STANDARD is the normal engine. HQ runs every voice 2x oversampled (cleaner sync, FM, folding and filter drive) for about twice the CPU.";
    if (id == ids::qualityRender) return "HQ When Rendering: bounce / export in HQ automatically, whatever the live setting.";
    if (id == ids::filterRouting) return "Filter Routing: Serial runs Filter 1 into Filter 2. Parallel runs them side by side.";
    if (id.startsWith ("env"))
    {
        if (has ("_attack"))  return "Attack: how long the sound takes to fade in after you press a key.";
        if (has ("_decay"))   return "Decay: how long it takes to fall from the peak to the sustain level.";
        if (has ("_sustain")) return "Sustain: the level held while the key is down.";
        if (has ("_release")) return "Release: how long the sound rings after you let go.";
        if (has ("_curve"))   return "Curve: bends the envelope segments. Negative = snappy, positive = slow and swelling.";
    }
    if (id.startsWith ("lfo"))
    {
        if (has ("_rate"))   return "Rate: how fast the LFO moves.";
        if (has ("_depth"))  return "Depth: scales this LFO's output everywhere it is routed.";
        if (has ("_phase"))  return "Phase: offsets where the LFO cycle starts.";
        if (has ("_smooth")) return "Smooth: rounds off sharp LFO edges to avoid clicks and make motion softer.";
        if (has ("_sync"))   return "Sync: locks the LFO to your project tempo.";
        if (has ("_shape"))  return "Shape: the waveform the LFO follows.";
        if (has ("_div"))    return "Division: the tempo-synced LFO cycle length.";
        if (has ("_on"))     return "LFO power: an LFO only moves anything while it's switched on. Off by default, so patches stay still unless the sound calls for motion.";
        if (id.contains ("_pt"))     return "Custom LFO point: one of 16 points of the hand-drawn shape. Draw on the LFO display to write them.";
    }
    if (id.startsWith ("eq_b"))
    {
        if (has ("_on"))   return "EQ band on / off. Double-click empty space on the EQ display to add a band, double-click a point to remove it.";
        if (has ("_type")) return "EQ band shape: bell, low / high shelf, 12 or 24 dB low / high cut, or notch.";
        if (has ("_freq")) return "EQ band frequency: drag the point left / right on the EQ display.";
        if (has ("_gain")) return "EQ band gain: drag the point up / down on the EQ display.";
        if (has ("_q"))    return "EQ band Q (width): scroll on the point. Higher = narrower.";
    }
    if (id.startsWith ("mb_"))
    {
        if (id == "mb_low_x")  return "Low Split: the crossover between the LOW and MID bands.";
        if (id == "mb_high_x") return "High Split: the crossover between the MID and HIGH bands.";
        if (has ("_gain"))  return "Band Gain: boosts or cuts this band after compression.";
        if (has ("_dthr"))  return "Down Threshold: level above which this band gets squashed down.";
        if (has ("_dratio")) return "Down Ratio: how hard loud parts of this band are pushed down.";
        if (has ("_uthr"))  return "Up Threshold: level below which quiet detail in this band is lifted.";
        if (has ("_uamt"))  return "Up Ratio: how strongly quiet detail in this band is pulled up.";
    }
    if (id.startsWith ("mod"))
    {
        if (has ("_src")) return "Mod Source: what moves the destination (an LFO, envelope, velocity, macro...).";
        if (has ("_dst")) return "Mod Destination: the parameter this slot moves.";
        if (has ("_amt")) return "Mod Amount: how much and in which direction the source moves the destination.";
    }
    if (id == ids::macro (0)) return "TONE: brightens the whole sound by opening both filters.";
    if (id == ids::macro (1)) return "MOVEMENT: increases LFO motion and adds chorus shimmer.";
    if (id == ids::macro (2)) return "TEXTURE: adds harmonic grit with wavefolding and saturation.";
    if (id == ids::macro (3)) return "SPACE: adds reverb, delay and stereo width.";
    if (id == ids::macro (4)) return "CHARACTER: drives the filters, folds the oscillators a touch and leans into saturation. Low = clean, high = gritty.";
    if (id == ids::macro (5)) return "WIDTH: spreads the unison and widens everything above the low end (the bass stays mono).";
    if (id == ids::macro (6)) return "PUNCH: snappier attacks and a short transient kick at the start of every note.";
    if (id == ids::macro (7)) return "AIR: lifts the very top end for sparkle and presence.";
    if (id.startsWith ("env4")) return helpTextFor (id.replace ("env4", "env1")).replace ("after you press a key", "after you press a key (ENV 4 is a free modulation envelope: route it in the matrix)");
    if (id == ids::velSens)   return "Velocity: how much playing harder makes the sound louder (and brighter). 0% (the default) = every note plays at full level, however hard you hit the key.";
    if (id == ids::masterPan) return "Pan: places the whole instrument left or right.";
    if (id == ids::rndRate)   return "Random Rate: how often the RANDOM modulation source picks a new value.";
    if (id == ids::rndSmooth) return "Random Smooth: 0% jumps (sample and hold), 100% glides smoothly between random values.";
    if (id == ids::rndSync)   return "Random Sync: picks new random values on the project tempo grid.";
    if (id == ids::rndDiv)    return "Random Division: the tempo-synced rate of the RANDOM source.";
    if (id == ids::stepOn)    return "Step Sequencer: 16 steps locked to your project tempo. MODULATE uses it as a mod source; TRIGGER plays held keys as a rhythm (hat rolls, perc loops, gated chords).";
    if (id == ids::stepMode)  return "Step Mode: MODULATE outputs the step levels as the STEP mod source. TRIGGER plays the keys you hold on every active step.";
    if (id == ids::stepRate)  return "Step Rate: length of one step. T = triplet, D = dotted.";
    if (id == ids::stepLength) return "Step Length: how many steps the pattern loops over.";
    if (id == ids::stepSwing) return "Step Swing: delays every second step for a shuffled groove.";
    if (id == ids::stepSmooth) return "Step Smooth: glides between step values in MODULATE mode.";
    if (id.startsWith ("step"))
    {
        if (has ("_lvl"))   return "Step Level: the value of this step (MODULATE) or its velocity (TRIGGER). 0% = rest.";
        if (has ("_rat"))   return "Ratchet: repeats this step 1-4 times inside its length. 2-4 = trap hat rolls.";
        if (has ("_len"))   return "Gate: how long this step's note holds. Long = open hat, short = closed hat.";
        if (has ("_pitch")) return "Step Pitch: transposes this step in semitones.";
    }
    if (id.startsWith ("smp_"))
    {
        if (id == ids::smpOn)        return "Sampler: plays a sample through the same filters, envelopes and effects as the oscillators.";
        if (id == ids::smpSample)    return "Sample: built-in sounds, or User Sample for a WAV/AIFF you dropped on the sampler.";
        if (id == ids::smpLevel)     return "Sampler Level: how loud the sample is in the mix.";
        if (id == ids::smpTune)      return "Sampler Tune: transposes the sample in semitones.";
        if (id == ids::smpFine)      return "Sampler Fine: small pitch offset in cents.";
        if (id == ids::smpStart)     return "Sample Start: skips into the sample. Great for cutting transients or finding a vowel.";
        if (id == ids::smpLoop)      return "Loop: keeps the sample playing between the loop points while the key is held.";
        if (id == ids::smpLoopStart) return "Loop Start: where the loop begins.";
        if (id == ids::smpLoopEnd)   return "Loop End: where the loop ends.";
        if (id == ids::smpReverse)   return "Reverse: plays the sample backwards.";
        if (id == ids::smpKeytrack)  return "Key Track: on = the sample follows the keyboard; off = every key plays it at its original pitch (drums).";
    }
    if (id == ids::soulX)         return "SOUL ENGINE horizontal axis: left is SOFT, right is AGGRESSIVE. Centre leaves the patch untouched.";
    if (id == ids::soulY)         return "SOUL ENGINE vertical axis: down is MELANCHOLY, up is EUPHORIA. Centre leaves the patch untouched.";
    if (id == ids::soulIntensity) return "Soul Intensity: how strongly the XY position changes the sound.";
    if (id == ids::soulCurve)     return "Soul Curve: negative reacts strongly near the centre, positive keeps the centre calm and saves the drama for the edges.";
    if (id == ids::soulSmooth)    return "Soul Smoothing: how long the sound takes to follow the XY pad. Longer = slow emotional morphs.";
    if (id == ids::divineAmount)  return "DIVINE INTERVENTION: at 0% the patch is untouched; at 100% the selected transformation is fully active.";
    if (id == ids::divineMode)    return "Divine Mode: which transformation Divine Intervention performs.";
    if (id.startsWith ("soul_"))
        for (int t = 0; t < kNumSoulTargets; ++t)
        {
            const auto& tg = soulTargets()[(size_t) t];
            if (id == ids::soul (t, "on")) return juce::String (tg.name) + ": include this target in the SOUL ENGINE. " + tg.help;
            if (id == ids::soul (t, "x"))  return juce::String (tg.name) + " amount toward AGGRESSIVE (negative = toward SOFT). " + tg.help;
            if (id == ids::soul (t, "y"))  return juce::String (tg.name) + " amount toward EUPHORIA (negative = toward MELANCHOLY). " + tg.help;
        }
    if (id == ids::subOn)      return "Turns the sub oscillator on or off.";
    if (id == ids::noiseOn)    return "Turns the noise layer on or off.";
    if (id == ids::satOn)      return "Turns the saturation effect on or off.";
    if (id == ids::satMix)     return "Saturation Mix: blends the saturated signal with the clean signal.";
    if (id == ids::choOn)      return "Turns the chorus effect on or off.";
    if (id == ids::choRate)    return "Chorus Rate: how fast the chorus voices drift.";
    if (id == ids::choMix)     return "Chorus Mix: how much chorus is blended in.";
    if (id == ids::dlyOn)      return "Turns the delay effect on or off.";
    if (id == ids::dlyMix)     return "Delay Mix: how loud the echoes are.";
    if (id == ids::dlyPingPong) return "Ping-Pong: bounces echoes between left and right.";
    if (id == ids::dlyTone)    return "Delay Tone: darkens or brightens each repeat.";
    if (id == ids::revOn)      return "Turns the reverb effect on or off.";
    if (id == ids::revDamp)    return "Reverb Damping: absorbs high frequencies for a darker, softer space.";
    if (id == ids::revWidth)   return "Reverb Width: how wide the reverb spreads in stereo.";
    if (id == ids::limOn)      return "Limiter: catches peaks so the output never clips.";
    if (id.endsWith ("_filtered")) return "Through Filter: on sends this source through the filters, off sends it straight past them (like Serum's routing), e.g. a clean sub under a filtered reese.";
    if (id == ids::subMode)    return "Sub: a clean sine/triangle/square one or two octaves below the played note. Great for weight under basses.";
    if (id == ids::subLevel)   return "Sub Level: how loud the sub oscillator is.";
    if (id == ids::noiseType)  return "Noise Type: White is bright and hissy, Pink is softer, Bright is airy, Dark is rumbly.";
    if (id == ids::noiseLevel) return "Noise Level: adds breath, air or texture.";
    if (id == ids::satDrive)   return "Saturation: warm harmonic distortion. Gentle at low values, aggressive at high values.";
    if (id == ids::choDepth)   return "Chorus Depth: how much the chorus thickens and widens the sound.";
    if (id == ids::dlyDiv)     return "Delay Time: tempo-synced echo spacing.";
    if (id == ids::dlyFeedback) return "Delay Feedback: how many echoes repeat.";
    if (id == ids::revMix)     return "Reverb Mix: how much space surrounds the sound.";
    if (id == ids::revSize)    return "Reverb Size: how large the virtual room is.";
    if (id == ids::voices)     return "Voices: maximum notes that can sound at once. Lower values save CPU.";
    if (id == ids::bendRange)  return "Bend Range: how many semitones the pitch wheel bends.";
    if (id == ids::glide)      return "Glide: slides the pitch between notes.";
    if (id == ids::voiceMode)  return "Poly plays chords. Mono plays one note at a time and restarts the envelopes on every key. Legato is also one note at a time, but overlapping notes slide without restarting the envelopes.";
    if (id == ids::master)     return "Master Volume: final output level.";
    if (id == ids::masterTune) return "Master Tune: shifts the tuning of the whole instrument in cents.";
    if (id == ids::limCeiling) return "Limiter Ceiling: the loudest the output is allowed to get.";
    if (id == ids::engineMode) return "Engine: Divine 5.0 (default) spreads unison voices hard across the stereo field the way Serum does, for fully wide stacks, with up to 16 voices per oscillator. Divine 4.0 keeps the low end of every unison stack solid (no thin, cancelling reese lows) and runs each voice through a warm analog output stage; 4.0 also has Serum-range unison detune and a filter drive that keeps punch. Divine 3.0, 2.0 and Classic 1.0 keep older sounds and projects exactly as they were made.";
    if (id == ids::analog)     return "Analog Drift: slow, organic wander in unison voices, pitch and filter cutoff, a little different on every note. 0% is perfectly static and digital; 30% feels alive; 100% is a worn-out tape machine. (Divine 2.0 engine.)";
    if (id == ids::revPredelay) return "Reverb Pre-Delay: a short gap before the reverb starts, so the dry note stays clear in front of the space.";
    if (auto t = arpHelpText (id); t.isNotEmpty()) return t;
    return fxHelpText (id);
}

} // namespace divinity
