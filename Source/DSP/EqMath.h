#pragma once
// 1.3 parametric EQ: band types, RBJ biquad design and magnitude response, shared by the DSP
// (FXChain EqModule) and the EQ display so the curve you see is exactly the filter you hear.
#include <juce_core/juce_core.h>
#include <cmath>
#include <complex>

namespace divinity::eq
{
    constexpr int kBands = 8;
    enum Type { Bell = 0, LowShelf, HighShelf, LowCut12, LowCut24, HighCut12, HighCut24, Notch };
    inline juce::StringArray typeNames() { return { "Bell", "Low Shelf", "High Shelf", "Low Cut 12", "Low Cut 24", "High Cut 12", "High Cut 24", "Notch" }; }
    inline bool hasGain (int t) { return t == Bell || t == LowShelf || t == HighShelf; }
    inline int sections (int t) { return t == LowCut24 || t == HighCut24 ? 2 : 1; }

    struct Coeffs { double b0 = 1, b1 = 0, b2 = 0, a1 = 0, a2 = 0; };

    /** One RBJ section. Shelves use Q (0.7071 reproduces the 1.0-1.2 fixed shelves exactly). */
    inline Coeffs design (int type, double fs, double f, double gainDb, double q, int section = 0)
    {
        f = juce::jlimit (10.0, fs * 0.45, f);
        q = juce::jmax (0.05, q);
        if (type == LowCut24 || type == HighCut24)   // Butterworth pair, scaled by the band's Q
            q = (section == 0 ? 0.5412 : 1.3066) * q / 0.7071;
        const double A = std::pow (10.0, gainDb / 40.0), w = juce::MathConstants<double>::twoPi * f / fs;
        const double c = std::cos (w), s = std::sin (w), al = s / (2.0 * q);
        double b0 = 1, b1 = 0, b2 = 0, a0 = 1, a1 = 0, a2 = 0;
        switch (type)
        {
            case LowShelf: { const double sA = 2.0 * std::sqrt (A) * al;
                b0 = A * ((A + 1) - (A - 1) * c + sA); b1 = 2 * A * ((A - 1) - (A + 1) * c); b2 = A * ((A + 1) - (A - 1) * c - sA);
                a0 = (A + 1) + (A - 1) * c + sA; a1 = -2 * ((A - 1) + (A + 1) * c); a2 = (A + 1) + (A - 1) * c - sA; break; }
            case HighShelf: { const double sA = 2.0 * std::sqrt (A) * al;
                b0 = A * ((A + 1) + (A - 1) * c + sA); b1 = -2 * A * ((A - 1) + (A + 1) * c); b2 = A * ((A + 1) + (A - 1) * c - sA);
                a0 = (A + 1) - (A - 1) * c + sA; a1 = 2 * ((A - 1) - (A + 1) * c); a2 = (A + 1) - (A - 1) * c - sA; break; }
            case LowCut12: case LowCut24:
                b0 = (1 + c) / 2; b1 = -(1 + c); b2 = (1 + c) / 2; a0 = 1 + al; a1 = -2 * c; a2 = 1 - al; break;
            case HighCut12: case HighCut24:
                b0 = (1 - c) / 2; b1 = 1 - c; b2 = (1 - c) / 2; a0 = 1 + al; a1 = -2 * c; a2 = 1 - al; break;
            case Notch:
                b0 = 1; b1 = -2 * c; b2 = 1; a0 = 1 + al; a1 = -2 * c; a2 = 1 - al; break;
            default: // Bell
                b0 = 1 + al * A; b1 = -2 * c; b2 = 1 - al * A; a0 = 1 + al / A; a1 = -2 * c; a2 = 1 - al / A; break;
        }
        return { b0 / a0, b1 / a0, b2 / a0, a1 / a0, a2 / a0 };
    }

    /** |H(f)| in dB of one band (all its sections). */
    inline double magnitudeDb (int type, double fs, double f0, double gainDb, double q, double f)
    {
        const std::complex<double> z = std::polar (1.0, -juce::MathConstants<double>::twoPi * f / fs);
        double mag = 1.0;
        for (int s = 0; s < sections (type); ++s)
        {
            const auto k = design (type, fs, f0, gainDb, q, s);
            const auto num = k.b0 + k.b1 * z + k.b2 * z * z, den = 1.0 + k.a1 * z + k.a2 * z * z;
            mag *= std::abs (num / den);
        }
        return 20.0 * std::log10 (juce::jmax (1.0e-9, mag));
    }
}
