// DIVINITY 1.3 factory bank: seven categories (BASS, SYNTH, LEAD, ARP/SEQUENCE, HATS, PERCS, FX),
// searchable style tags (Wave, Garage, Trap, Dubstep, DnB, Techno, Witch House, Cinematic ...), focused on
// garage and wave: smooth reeses and lush synths. Built from the strongest 1.2 designs (re-filed and
// re-tagged) plus new ones, including BARNACLE BOI DIRTY REESE matched to Ian's Serum bounce.
// Included inside FactoryPresetsV7.cpp's anonymous namespace (uses Patch / Spec).

static void buildBankV13 (std::vector<Spec>& specs)
{
    std::vector<Spec> pool;
    addCoreBank (pool);
    addGenreBanks (pool);

    // name -> new category + tags (style words first, then sound words). Anything not listed is retired.
    struct Map { const char* name; const char* cat; const char* tags; };
    static const Map keep[] = {
        // BASS: smooth reeses first, then garage / wave basses, subs and 808s
        { "Black Velvet Reese",     "BASS", "Wave Garage Reese Smooth Warm Wide" },
        { "Velvet Undertow Bass",   "BASS", "Wave Witch House Reese Smooth Warm" },
        { "Liquid Steel",           "BASS", "Wave DnB Reese Smooth Liquid" },
        { "Ghost Hoover",           "BASS", "Wave Reese Hoover Glide" },
        { "Mirror Vowel Reese",     "BASS", "Wave Garage Reese Vocal" },
        { "Weeping Vowel Bass",     "BASS", "Wave Witch House Vocal Bass" },
        { "Underpass Warp",         "BASS", "Garage Dark Garage Reese Detuned" },
        { "Bumping Warp Bass",      "BASS", "Garage Speed Garage UKG Bouncy" },
        { "Speed Garage Sub",       "BASS", "Garage UKG Sub Glide" },
        { "Shadow Sub Slide",       "BASS", "Garage Dark Garage Sub Glide" },
        { "Grime Square Bass",      "BASS", "Garage Grime Square" },
        { "Juicy Pluck Bass",       "BASS", "Garage UKG Pluck" },
        { "Round Sub",              "BASS", "Wave Garage Trap Sub Clean" },
        { "Heavy 808",              "BASS", "Trap Wave 808" },
        { "Distorted 808",          "BASS", "Trap Garage Grime 808 Distorted" },
        { "Classic Wub",            "BASS", "Dubstep Wobble" },
        // SYNTH: lush pads, chords and keys
        { "Frozen Horizon Pad",     "SYNTH", "Wave Witch House Pad Lush Wide" },
        { "Heavenly Saw Pad",       "SYNTH", "Wave Pad Supersaw Lush" },
        { "Ghost Choir Veil",       "SYNTH", "Wave Witch House Choir Airy" },
        { "Glass Cloud",            "SYNTH", "Wave Pad Glass Lush" },
        { "Analog Dusk",            "SYNTH", "Wave Pad Analog Warm" },
        { "PWM Velvet",             "SYNTH", "Garage Pad Soft" },
        { "Warm Strings",           "SYNTH", "Cinematic Wave Strings" },
        { "Choir of Ash",           "SYNTH", "Wave Cinematic Choir" },
        { "Night Bus Choir",        "SYNTH", "Dark Garage Wave Choir" },
        { "Late Night Rhodes Chords", "SYNTH", "Garage UKG Keys Chords Lush" },
        { "Warm Keys",              "SYNTH", "Garage Keys EPiano" },
        { "Two-Step Organ Stab",    "SYNTH", "Garage UKG Organ Stab" },
        { "Gospel Organ",           "SYNTH", "Garage Organ Keys" },
        { "Future Chord Stab",      "SYNTH", "Future Garage Stab Chords" },
        { "Ice Bell",               "SYNTH", "Garage Grime Eski Bell" },
        { "Rusty Bell",             "SYNTH", "Dark Garage Bell Lo-Fi" },
        // LEAD
        { "Neon Mirage Lead",       "LEAD", "Wave Lead Analog Glide" },
        { "Witch Vox Lead",         "LEAD", "Witch House Wave Lead Vocal" },
        { "Angel Choir Lead",       "LEAD", "Wave Lead Vocal Choir" },
        { "UKG Whistle Lead",       "LEAD", "Garage UKG Lead Square" },
        { "Vocal Chop Pluck",       "LEAD", "Garage UKG Pluck Vocal" },
        { "Silk Pluck Lead",        "LEAD", "Garage Wave Pluck Glass" },
        { "Hyper Supersaw Lead",    "LEAD", "Dubstep Trance Lead Supersaw" },
        { "Sync Wire Lead",         "LEAD", "Trap Lead Sync" },
        { "Chip Square Lead",       "LEAD", "Grime Garage Lead Chip 8bit Square" },
        { "Mono Analog Lead",       "LEAD", "Wave Lead Analog Mono" },
        // ARP/SEQUENCE
        { "Crystal Arp",            "ARP/SEQUENCE", "Wave Garage Arp Glass" },
        { "Halo Arp",               "ARP/SEQUENCE", "Wave DnB Arp Glass" },
        { "Pluck Cascade",          "ARP/SEQUENCE", "Wave Arp Kalimba" },
        { "Music Box Spiral",       "ARP/SEQUENCE", "Witch House Wave Arp Music Box" },
        { "Hypnotic Bloop",         "ARP/SEQUENCE", "Techno Arp" },
        { "Acid Sequence",          "ARP/SEQUENCE", "Techno Acid Sequence" },
        { "Trance Chop Chords",     "ARP/SEQUENCE", "Trance Sequence Chords" },
        // HATS
        { "Trap Hats Roll",         "HATS", "Trap Hats Loop" },
        { "Shaker Groove",          "HATS", "Garage Shaker Loop" },
        // PERCS
        { "Two-Step Snaps",         "PERCS", "Garage UKG Snap Loop" },
        { "Bounce Claps",           "PERCS", "Garage Trap Clap Loop" },
        { "Four Floor Kick",        "PERCS", "Techno Garage Kick Loop" },
        { "Tuned Ticks",            "PERCS", "Garage Techno Perc Loop" },
        // FX
        { "Sky Riser",              "FX", "FX Riser Build" },
        { "Deep Impact",            "FX", "FX Impact Cinematic" },
        { "Reverse Swell",          "FX", "FX Reverse Wave" },
        { "Trailer Boom",           "FX", "FX Cinematic Boom" },
        { "Metal Strike",           "FX", "FX Metal Hit" },
        { "Laser Zap",              "FX", "FX Zap Trap" },
        { "Storm Wash",             "FX", "FX Wind Atmos Wave" },
        { "Rain Window",            "FX", "FX Rain Atmos Wave Texture" },
        { "Vinyl Memory",           "FX", "FX Vinyl Atmos Lo-Fi Texture" },
    };
    for (auto& k : keep)
        for (auto& s : pool)
            if (s.name == k.name) { auto c = s; c.category = k.cat; c.tags = k.tags; specs.push_back (std::move (c)); break; }

    auto add = [&specs] (const char* cat, const char* name, const char* tags, const char* desc, Patch p)
    {
        Spec s; s.name = name; s.category = cat; s.tags = tags; s.description = desc; s.patch = std::move (p);
        specs.push_back (std::move (s));
    };
    auto P = [] { Patch p; p.drift (0.35); return p; };
    auto loop = [] (Patch& p, const char* sample, double lvl) { p.smp (sample, lvl, false).set (ids::osc (0, "on"), 0).set (ids::smpOn, 1); };

    // ---- BASS: the signature reese + new smooth reeses
    {   // matched to the "Bounce 9" Serum render: C1 saw stack (9 voices, ~+-35 cent spread, every voice equal)
        // over an in-tune sine at the fundamental, driven ladder filter ~4.7 kHz, wide (sides -7 dB), lows mostly mono
        Patch p; p.an (0, "Saw", 0.6).uni (0, 9, 0.155, 1.0).set (ids::osc (0, "blend"), 1.0)
            .an (1, "Sine", 0.85).set (ids::osc (1, "randphase"), 0)
            .filt (0, "MG Low 24", 4690.0, 0.22, 0.43).env (0, 0.005, 0.5, 1.0, 0.3).choice (ids::voiceMode, "Mono").drift (0.21)
            .set (fxids::stereoOn, 1).set (fxids::stereoWidth, 1.47).set (fxids::stereoMonoBass, 0);
        specs.insert (specs.begin(), {});
        auto& s = specs.front(); s.name = "BARNACLE BOI DIRTY REESE"; s.category = "BASS";
        s.tags = "Signature Barnacle Boi Wave Garage Reese Dirty Wide";
        s.description = "barnacle boi's own reese: a wide 9-voice saw stack over a clean sine, driven through the ladder filter";
        s.patch = std::move (p);
    }
    { auto p = P(); p.wt (0, "Reese Core", 0.3, 0.8).uni (0, 7, 0.18, 0.7).sub ("Sine -1", 0.5).filt (0, "Low Pass 24", 650, 0.1)
        .env (0, 0.01, 0.6, 0.95, 0.4).mono (40).sat (0.25, 0.5).reverb (0.4, 0.6, 0.12, 10.0, 0.6).stereo (1.2, true, 150.0);
      add ("BASS", "Silk Reese", "Wave Witch House Reese Smooth Soft", "the smoothest reese: seven soft voices under a low 24 dB filter", p); }
    { auto p = P(); p.an (0, "Saw", 0.7).uni (0, 5, 0.22, 0.8).an (1, "Square", 0.35).tune (1, -1).sub ("Sine -1", 0.45)
        .filt (0, "MG Low 24", 1100, 0.2, 0.3).env (0, 0.005, 0.5, 0.9, 0.3).mono (90).lfoSync (0, "Sine", "1/8 D", 1.0).mod ("LFO 1", "Filter 1 Cutoff", 0.2)
        .dist ("Tube", 0.25, 0.35).reverb (0.4, 0.6, 0.12, 10.0, 0.6).stereo (1.15, true, 150.0);
      add ("BASS", "Garage Glide Reese", "Garage UKG Speed Garage Reese Glide Smooth", "a smooth garage reese with long glide and a dotted-eighth filter bounce", p); }
    { auto p = P(); p.wt (0, "Saw Stack", 0.2, 0.8).uni (0, 6, 0.25, 0.8).sub ("Sine -1", 0.5).filt (0, "Low Pass 12", 800, 0.1)
        .env (0, 0.02, 0.6, 0.95, 0.5).mono (50).phaser (0.08, 0.5, 600, 0.25, 0.3).sat (0.25, 0.5).reverb (0.5, 0.6, 0.15, 15.0, 0.6).stereo (1.25, true, 150.0);
      add ("BASS", "Velour Reese", "Wave Witch House Reese Smooth Phaser", "a soft saw-stack reese breathing through a slow phaser", p); }

    // ---- SYNTH: new lush garage / wave
    { auto p = P(); p.wt (0, "Seventh Heaven", 0.5, 0.8).uni (0, 5, 0.18, 1.0).filt (0, "Low Pass 12", 3200, 0.1).env (0, 0.01, 1.2, 0.6, 1.2)
        .chorus (0.3, 0.5, 0.35).delay ("1/8 D", 0.35, 0.2).reverb (0.85, 0.5, 0.38, 25.0).stereo (1.3, true, 150.0);
      add ("SYNTH", "Lush Garage Chords", "Garage UKG Chords Lush Keys", "wide five-voice seventh chords with chorus and dotted delays", p); }
    { auto p = P(); p.wt (0, "Glass Halo", 0.4, 0.7).uni (0, 7, 0.25, 1.0).wt (1, "Saw Stack", 0.3, 0.4).tune (1, -1).uni (1, 5, 0.2, 1.0)
        .filt (0, "MG Low 24", 1800, 0.15).env (0, 1.2, 1.5, 0.9, 3.0).lfoSync (0, "Sine", "4 bars", 1.0).mod ("LFO 1", "Filter 1 Cutoff", 0.25)
        .chorus (0.22, 0.5, 0.32).reverb (0.93, 0.45, 0.55, 50.0).stereo (1.4, true, 180.0);
      add ("SYNTH", "Wave Dream Pad", "Wave Witch House Pad Lush Wide", "glass and saw stacks blooming slowly in a huge space", p); }

    // ---- HATS / PERCS: garage grooves
    { auto p = P(); loop (p, "Hat Closed", 0.8);
      p.steps ("9030903390309030", "1", "s", {}, "1/16", 16, 0.25, true).reverb (0.35, 0.6, 0.12).trans (0.5, -0.2);
      add ("HATS", "Two-Step Hats", "Garage UKG Hats Loop Swing", "swung 2-step closed hats with ghost notes", p); }
    { auto p = P(); loop (p, "Hat Open", 0.75);
      p.steps ("0090009000900090", "1", "s", {}, "1/16", 16, 0.15, true).reverb (0.4, 0.6, 0.12).trans (0.4, 0.0);
      add ("HATS", "Offbeat Open Hats", "Garage Speed Garage Hats Loop", "open hats on every offbeat", p); }
    { auto p = P(); loop (p, "Rim", 0.8);
      p.steps ("0900090009000909", "1", "s", { 0, 0, 0, 3 }, "1/16", 16, 0.2, true).delay ("1/8 D", 0.3, 0.12).reverb (0.45, 0.6, 0.12).trans (0.4, -0.2);
      add ("PERCS", "Skippy Rims", "Garage Dark Garage Rim Loop", "skippy swung rimshots with a pitched ghost", p); }
}
