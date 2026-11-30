// DIVINITY 1.2 core bank: six hand-designed, modern, thick and warm presets per sound category.
// Built the way current wavetable-synth packs are: stacked unison + a second layer, a clean sine sub
// under everything low, analog drift, tape/tube colour, OTT-style multiband glue, a rounded top end,
// width above a mono low end, and real space (chorus, ping-pong delay, big reverb) on melodic sounds.
// Included inside FactoryPresetsV7.cpp's anonymous namespace (uses Patch / Spec).

static void addCoreBank (std::vector<Spec>& out)
{
    auto add = [&out] (const char* cat, const char* name, const char* tags, const char* desc, Patch p)
    {
        Spec s; s.name = name; s.category = cat; s.tags = tags; s.description = desc; s.patch = std::move (p);
        out.push_back (std::move (s));
    };
    auto P = [] { Patch p; p.drift (0.4); return p; };
    // warm finishing: tape colour + a warm tilt (more low-mids, softer air)
    auto warm = [] (Patch& p, bool low) { p.sat (low ? 0.3 : 0.22, 0.55).eq (low ? 1.0 : 2.5, 900.0, -1.0, -2.5, 140.0, 7000.0); };
    // modern glue: OTT-style multiband + gentle bus compression
    auto glue = [] (Patch& p, double d) { p.ott (d, 0.35).comp (-16.0, 2.5, 2.0, 15.0, 150.0); };
    auto bassSpace = [] (Patch& p) { p.reverb (0.4, 0.6, 0.12, 10.0, 0.6).stereo (1.15, true, 150.0); };
    auto leadSpace = [] (Patch& p) { p.delay ("1/8 D", 0.35, 0.22).reverb (0.72, 0.5, 0.26, 25.0).stereo (1.3, true, 150.0); };
    auto padSpace  = [] (Patch& p) { p.chorus (0.22, 0.5, 0.32).reverb (0.9, 0.5, 0.5, 40.0).stereo (1.4, true, 180.0); };
    auto loop = [] (Patch& p, const char* sample, double lvl) { p.smp (sample, lvl, false).set (ids::osc (0, "on"), 0).set (ids::smpOn, 1); };

    //==========================================================================
    {
        const char* C = "REESE";
        { auto p = P(); p.wt (0, "Reese Core", 0.35, 0.8).uni (0, 5, 0.3, 0.6).an (1, "Saw", 0.45).uni (1, 3, 0.2, 0.5).sub ("Sine -1", 0.55)
            .filt (0, "MG Low 24", 900, 0.2, 0.35).env (0, 0.005, 0.6, 0.95, 0.35).mono (30).phaser (0.12, 0.5, 800, 0.3, 0.25).dist ("Tube", 0.3, 0.4);
          warm (p, true); glue (p, 0.35); bassSpace (p);
          add (C, "Black Velvet Reese", "Reese Detuned Warm Mono", "a wavetable reese + analog saw stack over a clean sine sub, slow phaser, tube-warm", p); }
        { auto p = P(); p.wt (0, "Neuro Growl", 0.5, 0.8).uni (0, 4, 0.25, 0.5).sub ("Sine -1", 0.5).filt (0, "Comb -", 500, 0.45, 0.3)
            .env (0, 0.005, 0.5, 0.9, 0.3).mono (20).lfoSync (0, "Sine", "1/2", 1.0).mod ("LFO 1", "Osc A WT Pos", 0.35).dist ("Fuzz", 0.35, 0.45);
          warm (p, true); glue (p, 0.5); bassSpace (p);
          add (C, "Neuro Coil Reese", "Reese Neuro Mono", "a comb-filtered neuro reese whose table position moves every half bar", p); }
        { auto p = P(); p.an (0, "Saw", 0.8).uni (0, 7, 0.45, 0.7).an (1, "Square", 0.4).tune (1, -1).sub ("Sine -1", 0.4)
            .filt (0, "MG Low 24", 1300, 0.25, 0.3).env (0, 0.02, 0.6, 0.95, 0.4).mono (60).dist ("Overdrive", 0.25, 0.35);
          warm (p, true); glue (p, 0.3); bassSpace (p);
          add (C, "Ghost Hoover", "Reese Hoover Glide", "a seven-voice analog saw hoover with a square an octave down and long glide", p); }
        { auto p = P(); p.wt (0, "Saw Stack", 0.4, 0.8).uni (0, 6, 0.22, 0.6).sub ("Sine -1", 0.5).filt (0, "Low Pass 24", 700, 0.3, 0.3)
            .env (0, 0.005, 0.6, 0.95, 0.4).mono (35).lfoSync (0, "Sine", "4 bars", 1.0).mod ("LFO 1", "Filter 1 Cutoff", 0.3).dist ("Tape", 0.35, 0.5);
          warm (p, true); glue (p, 0.35); bassSpace (p);
          add (C, "Liquid Steel", "Reese Liquid Warm", "a soft six-voice saw reese that opens and closes over four bars, for liquid rollers", p); }
        { auto p = P(); p.wt (0, "Vowel Sweep", 0.4, 0.8).uni (0, 4, 0.28, 0.5).sub ("Sine -1", 0.45).filt (0, "Formant", 900, 0.35, 0.3)
            .env (0, 0.005, 0.5, 0.9, 0.3).mono (25).dist ("Diode", 0.3, 0.4);
          warm (p, true); glue (p, 0.45); bassSpace (p);
          add (C, "Mirror Vowel Reese", "Reese Vocal Mono", "a vowel-table reese through a formant filter: talks while it beats", p); }
        { auto p = P(); p.wt (0, "Fuzz Tri", 0.5, 0.75).uni (0, 3, 0.35, 0.5).an (1, "Saw", 0.5).tune (1, -1).sub ("Sine -1", 0.5)
            .filt (0, "MG Low 24", 600, 0.3, 0.5).env (0, 0.005, 0.5, 0.95, 0.3).mono (15).dist ("Square Fuzz", 0.3, 0.35);
          warm (p, true); glue (p, 0.45); bassSpace (p);
          add (C, "Tar Pit", "Reese Heavy Fuzz Mono", "a fuzzed triangle reese with a saw an octave below: thick, low and sticky", p); }
    }

    //==========================================================================
    {
        const char* C = "BASS";
        { auto p = P(); p.an (0, "Sine", 0.9).tight (0, 0.25).env (1, 0.0, 0.08, 0.0, 0.05).mod ("ENV 2", "Osc A Pitch", 1.0)
            .env (0, 0.001, 2.2, 0.0, 0.8).dist ("Tube", 0.45, 0.6, 0.5).mono (40, false);
          warm (p, true); bassSpace (p);
          add (C, "Heavy 808", "808 Bass Trap Mono", "a long sine 808 with a fast pitch drop and tube saturation", p); }
        { auto p = P(); p.an (0, "Sine", 0.9).tight (0, 0.25).an (1, "Triangle", 0.2).filt (0, "Low Pass 12", 400, 0.1).env (0, 0.003, 0.5, 1.0, 0.2)
            .mono (0, false); warm (p, true); bassSpace (p);
          add (C, "Round Sub", "Sub Bass Mono Clean", "a round sine sub with a touch of triangle so it reads on small speakers", p); }
        { auto p = P(); p.wt (0, "Square Stack", 0.4, 0.8).uni (0, 3, 0.15, 0.5).sub ("Sine -1", 0.45).filt (0, "MG Low 24", 500, 0.3, 0.3)
            .env (0, 0.002, 0.35, 0.6, 0.2).env (1, 0.0, 0.22, 0.0, 0.15).mod ("ENV 2", "Filter 1 Cutoff", 0.55).mono (0, false);
          warm (p, true); glue (p, 0.35); bassSpace (p);
          add (C, "Juicy Pluck Bass", "Bass Pluck Mono", "a stacked square bass with a filter snap on every note", p); }
        { auto p = P(); p.wt (0, "Growl FM", 0.3, 0.8).uni (0, 2, 0.1, 0.4).sub ("Sine -1", 0.45).filt (0, "Low Pass 24", 1100, 0.25)
            .env (0, 0.002, 0.4, 0.7, 0.2).env (1, 0.0, 0.3, 0.0, 0.2).mod ("ENV 2", "Filter 1 Cutoff", 0.4).mono (20).dist ("Overdrive", 0.3, 0.35);
          warm (p, true); glue (p, 0.4); bassSpace (p);
          add (C, "FM Rubber", "Bass FM Bouncy", "a rubbery FM bass with a soft filter pop", p); }
        { auto p = P(); p.wt (0, "Saw Fold", 0.45, 0.8).uni (0, 5, 0.25, 0.8).fold (0, 0.25).sub ("Sine -1", 0.5).filt (0, "MG Low 24", 1500, 0.2)
            .env (0, 0.003, 0.5, 0.85, 0.25).mono (10).dist ("Hard Clip", 0.3, 0.3);
          warm (p, true); glue (p, 0.55); bassSpace (p);
          add (C, "Wide Mid Bass", "Bass Mid Wide Mono", "a folded, wide mid-bass glued with OTT over a mono sine sub", p); }
        { auto p = P(); p.an (0, "Sine", 0.9).tight (0, 0.25).env (1, 0.0, 0.06, 0.0, 0.05).mod ("ENV 2", "Osc A Pitch", 1.0)
            .env (0, 0.001, 1.4, 0.0, 0.5).dist ("Hard Clip", 0.55, 0.7, 0.45).mono (30, false);
          warm (p, true); glue (p, 0.3); bassSpace (p);
          add (C, "Distorted 808", "808 Bass Distorted Mono", "a short, hard-clipped 808 that slaps through any speaker", p); }
    }

    //==========================================================================
    {
        const char* C = "LEAD";
        { auto p = P(); p.wt (0, "Saw Stack", 0.5, 0.75).uni (0, 9, 0.32, 1.0).an (1, "Saw", 0.3).tune (1, 1).uni (1, 3, 0.15, 0.8)
            .filt (0, "MG Low 24", 4200, 0.15).env (0, 0.005, 0.4, 0.85, 0.45).dist ("Overdrive", 0.2, 0.3);
          warm (p, false); glue (p, 0.45); leadSpace (p);
          add (C, "Hyper Supersaw Lead", "Lead Supersaw Wide", "a nine-voice supersaw with an octave saw layer, OTT and ping-pong space", p); }
        { auto p = P(); p.wt (0, "Glass FM", 0.5, 0.8).uni (0, 3, 0.12, 0.8).filt (0, "Low Pass 12", 5200, 0.15)
            .env (0, 0.002, 0.6, 0.3, 0.5).env (1, 0.0, 0.35, 0.0, 0.3).mod ("ENV 2", "Filter 1 Cutoff", 0.5);
          warm (p, false); leadSpace (p); p.reverb (0.88, 0.45, 0.36, 25.0);
          add (C, "Silk Pluck Lead", "Lead Pluck Glass", "a glassy FM pluck lead with a soft filter snap", p); }
        { auto p = P(); p.wt (0, "Laser Sync", 0.55, 0.8).uni (0, 3, 0.15, 0.8).filt (0, "MG Low 24", 3600, 0.25).env (0, 0.005, 0.4, 0.8, 0.4)
            .mono (70).lfo (0, "Sine", 5.5, 0.25).mod ("LFO 1", "Osc A Pitch", 0.02).dist ("Overdrive", 0.3, 0.35).comp (-24.0, 3.0, 12.0);
          warm (p, false); leadSpace (p);
          add (C, "Sync Wire Lead", "Lead Sync Vibrato", "a hard-sync lead with gentle vibrato and glide", p); }
        { auto p = P(); p.wt (0, "Talk Box", 0.45, 0.8).uni (0, 3, 0.12, 0.8).filt (0, "Formant", 1300, 0.4).env (0, 0.02, 0.6, 0.8, 0.5)
            .mono (90).chorus (0.3, 0.4, 0.25); warm (p, false); leadSpace (p);
          add (C, "Angel Choir Lead", "Lead Vocal Glide", "a talk-box formant lead with a long glide", p); }
        { auto p = P(); p.an (0, "Square", 0.75).pw (0, 0.25).an (1, "Square", 0.3).tune (1, 1).filt (0, "Low Pass 12", 6000, 0.1)
            .env (0, 0.002, 0.3, 0.8, 0.2).mono (25).lfo (0, "Square", 12.0, 0.4).mod ("LFO 1", "Osc A Pitch", 0.01).crush (10, 2, 0.35);
          warm (p, false); leadSpace (p); p.reverb (0.82, 0.45, 0.35, 20.0);
          add (C, "Chip Square Lead", "Lead Chip 8bit", "a narrow pulse + octave square with a little bitcrush: 8-bit and grime/eski leads", p); }
        { auto p = P(); p.an (0, "Saw", 0.75).uni (0, 2, 0.08, 0.6).an (1, "Square", 0.35).tune (1, -1).filt (0, "MG Low 24", 2400, 0.3, 0.25)
            .env (0, 0.005, 0.5, 0.75, 0.4).env (1, 0.0, 0.4, 0.2, 0.3).mod ("ENV 2", "Filter 1 Cutoff", 0.35).mono (60);
          warm (p, false); leadSpace (p);
          add (C, "Mono Analog Lead", "Lead Analog Mono", "a fat two-oscillator analog mono lead with glide", p); }
    }

    //==========================================================================
    {
        const char* C = "SYNTH";
        { auto p = P(); p.wt (0, "Square Stack", 0.5, 0.8).uni (0, 5, 0.2, 0.9).filt (0, "Low Pass 12", 3000, 0.15).env (0, 0.002, 0.35, 0.0, 0.3)
            .env (1, 0.0, 0.25, 0.0, 0.2).mod ("ENV 2", "Filter 1 Cutoff", 0.5); warm (p, false); glue (p, 0.45); leadSpace (p); p.reverb (0.85, 0.45, 0.35, 25.0);
          add (C, "Future Chord Stab", "Stab Chords Future", "a stacked square chord stab with OTT, for future bass and melodic drops", p); }
        { auto p = P(); p.wt (0, "E-Piano Tine", 0.4, 0.8).uni (0, 2, 0.08, 0.7).filt (0, "Low Pass 12", 4200, 0.1).env (0, 0.005, 1.4, 0.35, 1.0)
            .chorus (0.35, 0.5, 0.35).delay ("1/4", 0.3, 0.2).reverb (0.75, 0.5, 0.32, 25.0); warm (p, false);
          add (C, "Warm Keys", "Keys EPiano Chorus", "a chorused electric piano with a quarter-note delay", p); }
        { auto p = P(); p.wt (0, "Brass Swell", 0.5, 0.8).uni (0, 4, 0.15, 0.8).filt (0, "MG Low 24", 1800, 0.2).env (0, 0.08, 0.6, 0.8, 0.5)
            .env (1, 0.05, 0.4, 0.3, 0.4).mod ("ENV 2", "Filter 1 Cutoff", 0.3).chorus (0.3, 0.35, 0.2); warm (p, false); leadSpace (p);
          add (C, "Brass Bloom", "Brass Chords Warm", "a warm brass section that blooms on every chord", p); }
        { auto p = P(); p.wt (0, "Organ Gospel", 0.4, 0.8).uni (0, 2, 0.05, 0.6).filt (0, "Low Pass 12", 5000, 0.1).env (0, 0.005, 0.3, 0.9, 0.3)
            .chorus (0.6, 0.5, 0.3).delay ("1/4", 0.3, 0.15).reverb (0.85, 0.45, 0.35, 15.0); warm (p, false);
          add (C, "Gospel Organ", "Organ Keys Rotary", "a gospel organ with a fast rotary-style chorus", p); }
        { auto p = P(); p.an (0, "Saw", 0.7).uni (0, 4, 0.18, 0.9).an (1, "Triangle", 0.3).tune (1, 1).filt (0, "MG Low 24", 2000, 0.2)
            .env (0, 0.02, 0.8, 0.7, 0.8); warm (p, false); leadSpace (p);
          add (C, "Poly Velvet", "Synth Poly Analog", "a soft four-voice analog poly with a triangle octave on top", p); }
        { auto p = P(); p.wt (0, "Bell FM", 0.45, 0.75).wt (1, "Glass Halo", 0.4, 0.3).tune (1, 1).filt (0, "Low Pass 12", 6000, 0.1).env (0, 0.002, 1.4, 0.15, 1.4)
            .chorus (0.3, 0.45, 0.3).delay ("1/8 D", 0.35, 0.2).reverb (0.85, 0.45, 0.35, 25.0); warm (p, false);
          add (C, "Ice Bell", "Bell FM Eski", "an icy FM bell with a glass octave, chorus and dotted delays", p); }
    }

    //==========================================================================
    {
        const char* C = "PAD";
        { auto p = P(); p.wt (0, "Saw Stack", 0.35, 0.75).uni (0, 7, 0.3, 0.9).wt (1, "Glass Halo", 0.5, 0.4).tune (1, 1).uni (1, 4, 0.18, 1.0)
            .filt (0, "MG Low 24", 2400, 0.15).env (0, 0.9, 1.5, 0.9, 2.5).lfoSync (0, "Sine", "4 bars", 1.0).mod ("LFO 1", "Filter 1 Cutoff", 0.25);
          warm (p, false); padSpace (p);
          add (C, "Heavenly Saw Pad", "Pad Supersaw Wide", "a seven-voice saw pad with an octave of glass, slowly opening over four bars", p); }
        { auto p = P(); p.wt (0, "Choir Formant", 0.45, 0.8).uni (0, 5, 0.2, 1.0).noise ("Pink", 0.05).filt (0, "Low Pass 12", 3000, 0.1)
            .env (0, 1.2, 2.0, 0.85, 3.0); warm (p, false); padSpace (p);
          add (C, "Choir of Ash", "Pad Choir Airy", "a five-voice formant choir with a breath of pink noise", p); }
        { auto p = P(); p.wt (0, "String Ensemble", 0.5, 0.8).uni (0, 6, 0.2, 1.0).filt (0, "Low Pass 12", 2600, 0.1).env (0, 0.6, 1.0, 0.9, 2.0);
          warm (p, false); padSpace (p);
          add (C, "Warm Strings", "Pad Strings Warm", "a six-voice string ensemble with a rounded top", p); }
        { auto p = P(); p.wt (0, "Glass Halo", 0.5, 0.75).uni (0, 6, 0.22, 1.0).filt (0, "Low Pass 12", 3800, 0.1).env (0, 0.8, 1.2, 0.85, 2.5);
          warm (p, false); padSpace (p); p.reverb (0.92, 0.45, 0.55, 50.0);
          add (C, "Glass Cloud", "Pad Glass Airy", "a shimmering six-voice glass pad in a huge room", p); }
        { auto p = P(); p.an (0, "Saw", 0.7).uni (0, 5, 0.25, 0.9).an (1, "Triangle", 0.35).tune (1, -1).filt (0, "MG Low 24", 1300, 0.2)
            .env (0, 0.5, 1.0, 0.9, 2.0); warm (p, false); padSpace (p);
          add (C, "Analog Dusk", "Pad Analog Warm", "a five-voice analog saw pad with a triangle octave below", p); }
        { auto p = P(); p.wt (0, "PWM Wide", 0.5, 0.75).uni (0, 4, 0.2, 1.0).filt (0, "MG Low 24", 2200, 0.15).env (0, 0.4, 1.0, 0.85, 1.8);
          warm (p, false); padSpace (p);
          add (C, "PWM Velvet", "Pad PWM Soft", "a wide pulse-width pad, soft and silky", p); }
    }

    //==========================================================================
    {
        const char* C = "TEXTURE";
        { auto p = P(); p.smp ("Tape Hiss", 0.4, false).wt (0, "Glass Halo", 0.3, 0.35).uni (0, 4, 0.2, 1.0).filt (0, "Low Pass 12", 3500, 0.1)
            .env (0, 1.5, 1.0, 1.0, 3.0); padSpace (p);
          add (C, "Static Snowfall", "Texture Tape Glass", "tape hiss under a faint glass pad", p); }
        { auto p = P(); p.smp ("Rain", 0.6, false).wt (0, "Choir Formant", 0.4, 0.3).uni (0, 3, 0.15, 1.0).filt (0, "Band Pass", 1200, 0.2)
            .env (0, 1.5, 1.0, 1.0, 3.0); padSpace (p);
          add (C, "Rain Window", "Texture Rain Choir", "rain against glass with a quiet choir behind it", p); }
        { auto p = P(); p.smp ("Wind", 0.5, false).wt (0, "Choir Formant", 0.6, 0.35).uni (0, 3, 0.2, 1.0).filt (0, "Low Pass 12", 2800, 0.1)
            .env (0, 2.0, 1.0, 1.0, 3.0); padSpace (p);
          add (C, "Wind Choir", "Texture Wind Choir", "wind and a distant-sounding choir", p); }
        { auto p = P(); p.smp ("Air Breath", 0.6, true).noise ("Pink", 0.1).set (ids::osc (0, "on"), 0).filt (0, "Band Pass", 1600, 0.3)
            .env (0, 1.0, 1.0, 0.9, 2.5); padSpace (p); p.reverb (0.92, 0.35, 0.55, 40.0);
          add (C, "Frozen Breath", "Texture Breath Airy", "breath and pink noise through a band-pass", p); }
        { auto p = P(); p.smp ("Vinyl Crackle", 0.45, false).wt (0, "E-Piano Tine", 0.4, 0.35).filt (0, "Low Pass 12", 2500, 0.1)
            .env (0, 0.5, 1.5, 0.8, 2.5); padSpace (p);
          add (C, "Vinyl Memory", "Texture Vinyl Keys", "vinyl crackle with a soft, worn e-piano", p); }
        { auto p = P(); p.an (0, "Saw", 0.6).uni (0, 5, 0.3, 1.0).tune (0, -1).sub ("Sine -1", 0.35).filt (0, "Low Pass 12", 500, 0.2)
            .env (0, 2.0, 1.0, 1.0, 3.0).lfo (0, "Sine", 0.08, 1.0).mod ("LFO 1", "Filter 1 Cutoff", 0.2); padSpace (p);
          add (C, "Low Drone Bed", "Texture Drone Warm", "a low, warm saw drone that slowly breathes its filter", p); }
    }

    //==========================================================================
    {
        const char* C = "SEQUENCE";
        { auto p = P(); p.wt (0, "Glass FM", 0.45, 0.75).filt (0, "Low Pass 12", 5500, 0.1).env (0, 0.002, 0.5, 0.0, 0.5)
            .arp ("Up/Down", "1/16", 2, 0.45).delay ("1/8 D", 0.4, 0.22).reverb (0.75, 0.45, 0.3); warm (p, false);
          add (C, "Crystal Arp", "Sequence Arp Glass", "a glassy FM arp over two octaves: hold a chord", p); }
        { auto p = P(); p.wt (0, "Kalimba", 0.4, 0.75).wt (1, "Glass Halo", 0.5, 0.3).tune (1, 1).filt (0, "Low Pass 12", 6000, 0.1)
            .env (0, 0.002, 0.8, 0.0, 1.0).arp ("Up", "1/16", 3, 0.4).delay ("1/8 D", 0.45, 0.25).reverb (0.8, 0.45, 0.35); warm (p, false);
          add (C, "Pluck Cascade", "Sequence Arp Kalimba", "a kalimba + glass arp cascading over three octaves: hold a chord", p); }
        { auto p = P(); p.an (0, "Saw", 0.8).filt (0, "Low Pass 24", 600, 0.7, 0.4).env (0, 0.002, 0.2, 0.3, 0.1).env (1, 0.0, 0.2, 0.0, 0.1)
            .mod ("ENV 2", "Filter 1 Cutoff", 0.6).steps ("9797979797979797", "1", "s", { 0, 0, 12, 0, 7, 0, 3, 0, 0, 12, 0, 10, 7, 0, 5, 0 }, "1/16", 16, 0.0, false)
            .dist ("Diode", 0.3, 0.4).delay ("1/8 D", 0.4, 0.22).reverb (0.85, 0.5, 0.3); warm (p, false);
          add (C, "Acid Sequence", "Sequence Acid Steps", "a resonant saw acid line from the step sequencer: hold one key", p); }
        { auto p = P(); p.wt (0, "Reso PD", 0.4, 0.8).filt (0, "MG Low 24", 1800, 0.45).env (0, 0.002, 0.3, 0.0, 0.25)
            .arp ("Up/Down", "1/16", 2, 0.45).delay ("1/8 D", 0.4, 0.25).reverb (0.85, 0.5, 0.32); warm (p, false);
          add (C, "Hypnotic Bloop", "Sequence Arp Techno", "a resonant phase-distortion blip arpeggiated in sixteenths", p); }
        { auto p = P(); p.wt (0, "Saw Stack", 0.4, 0.75).uni (0, 7, 0.28, 1.0).filt (0, "MG Low 24", 3200, 0.15).env (0, 0.005, 0.3, 0.9, 0.3)
            .steps ("9090909909909090", "1", "s", {}, "1/16", 16, 0.0, false).reverb (0.8, 0.5, 0.3); warm (p, false); glue (p, 0.4); leadSpace (p);
          add (C, "Trance Chop Chords", "Sequence Trance Chords", "a supersaw chord chopped into a sixteenth trance rhythm: hold a chord", p); }
        { auto p = P(); p.wt (0, "Music Box", 0.4, 0.75).filt (0, "Low Pass 12", 5500, 0.1).env (0, 0.002, 1.2, 0.0, 1.2)
            .arp ("Up", "1/8", 2, 0.5).delay ("1/4", 0.35, 0.22).reverb (0.85, 0.4, 0.42, 30.0);
          add (C, "Music Box Spiral", "Sequence Arp Music Box", "a fragile music-box arp in a big reverb", p); }
    }

    //==========================================================================
    {
        const char* C = "PERCUSSION";
        { auto p = P(); loop (p, "Hat Closed", 0.8);
          p.steps ("9393993993939939", "1121112111211121", "s", {}, "1/16", 16, 0.08, true).reverb (0.3, 0.6, 0.12, 0.0).trans (0.5, -0.2);
          add (C, "Trap Hats Roll", "Hats Trap Loop", "tempo-synced closed hats with ratchet rolls: hold one key", p); }
        { auto p = P(); loop (p, "Snap", 0.8);
          p.steps ("0090009000900099", "1", "s", {}, "1/16", 16, 0.18, true).reverb (0.5, 0.5, 0.15, 5.0).trans (0.4, 0.0);
          add (C, "Two-Step Snaps", "Snap Garage Loop", "swung 2-step snaps with a double hit", p); }
        { auto p = P(); loop (p, "Kick Thump", 0.9);
          p.steps ("9000900090009000", "1", "s", {}, "1/16", 16, 0.0, true).reverb (0.35, 0.7, 0.12, 0.0).trans (0.5, -0.3).dist ("Tube", 0.25, 0.3);
          add (C, "Four Floor Kick", "Kick Techno Loop", "a warm four-on-the-floor kick", p); }
        { auto p = P(); loop (p, "Shaker", 0.7);
          p.steps ("3393339333933393", "1", "s", { 0, 0, 5, 0, 0, 0, 5, 0 }, "1/16", 16, 0.22, true).flanger (0.2, 0.4, 0.3, 0.25).reverb (0.35, 0.6, 0.12).trans (0.5, -0.2);
          add (C, "Shaker Groove", "Shaker Groove Loop", "a heavily swung shaker accenting the offbeats, with a slow flange", p); }
        { auto p = P(); loop (p, "Clap", 0.8);
          p.steps ("0000900000009009", "1", "s", {}, "1/16", 16, 0.12, true).reverb (0.6, 0.5, 0.18, 5.0).trans (0.4, 0.0);
          add (C, "Bounce Claps", "Clap Bounce Loop", "a bouncy clap on the backbeat with a pickup", p); }
        { auto p = P(); loop (p, "Perc Tick", 0.8);
          p.steps ("9070907090709070", "1", "s", { 0, 0, 12, 0, 7, 0, 0, 12 }, "1/16", 16, 0.05, true).delay ("1/16 D", 0.35, 0.18).reverb (0.5, 0.5, 0.15);
          add (C, "Tuned Ticks", "Perc Tuned Loop", "a pitched percussion tick pattern with dotted echoes", p); }
    }

    //==========================================================================
    {
        const char* C = "FX";
        { auto p = P(); p.noise ("White", 0.6).set (ids::osc (0, "on"), 0).filt (0, "Band Pass", 400, 0.5).env (0, 3.0, 0.5, 1.0, 1.0)
            .env (1, 3.5, 0.1, 1.0, 0.5).mod ("ENV 2", "Filter 1 Cutoff", 0.9).reverb (0.85, 0.35, 0.45, 30.0);
          add (C, "Sky Riser", "FX Noise Build Riser", "white noise lifting through a band-pass over three seconds", p); }
        { auto p = P(); loop (p, "Impact Boom", 0.9); p.set (ids::stepOn, 0).reverb (0.92, 0.4, 0.45, 10.0).eq (2.0, 500, -1.0, -2.0);
          add (C, "Deep Impact", "FX Impact Hit", "a heavy impact hit with a long tail", p); }
        { auto p = P(); loop (p, "Reverse Swell", 0.7); p.set (ids::stepOn, 0).reverb (0.9, 0.4, 0.45, 20.0);
          add (C, "Reverse Swell", "FX Reverse Swell", "a reversed swell blooming into reverb", p); }
        { auto p = P(); loop (p, "Metal Hit", 0.7); p.set (ids::stepOn, 0).delay ("1/8 D", 0.45, 0.3).reverb (0.85, 0.45, 0.4, 20.0);
          add (C, "Metal Strike", "FX Metal Hit", "a metallic hit ringing into delays and a big room", p); }
        { auto p = P(); p.an (0, "Saw", 0.7).uni (0, 3, 0.2, 0.8).env (1, 0.0, 0.25, 0.0, 0.2).mod ("ENV 2", "Osc A Pitch", 1.0)
            .env (0, 0.001, 0.35, 0.0, 0.3).filt (0, "Low Pass 12", 4000, 0.2).delay ("1/8 D", 0.5, 0.3).reverb (0.7, 0.5, 0.25);
          add (C, "Laser Zap", "FX Zap Pitch", "a pitch-zapping saw laser into dotted delays", p); }
        { auto p = P(); loop (p, "Wind", 0.6); p.set (ids::stepOn, 0).noise ("Pink", 0.15).filt (0, "Band Pass", 900, 0.3)
            .phaser (0.1, 0.7, 900, 0.4, 0.4).reverb (0.9, 0.4, 0.45, 30.0).comp (-30.0, 3.0, 14.0);
          add (C, "Storm Wash", "FX Wind Wash", "wind and noise washing through a slow phaser", p); }
    }
}
