// DIVINITY 2.0: extended DRUMS (tempo-synced step loops, hold one key) and FX banks.
// Included inside FactoryPresetsV7.cpp's anonymous namespace (uses Patch / Spec).

static void addDrumsAndFx (std::vector<Spec>& out)
{
    auto add = [&out] (const char* cat, const char* name, const char* tags, const char* desc, Patch p)
    {
        Spec s; s.name = name; s.category = cat; s.tags = tags; s.description = desc; s.patch = std::move (p);
        out.push_back (std::move (s));
    };
    auto loop = [] (const char* sample, double lvl) { Patch p; p.smp (sample, lvl, false).set (ids::osc (0, "on"), 0).set (ids::smpOn, 1); return p; };
    const char* D = "DRUMS";
    { auto p = loop ("Hat Closed", 0.8); p.steps ("9030903390309030", "1", "s", {}, "1/16", 16, 0.25, true).reverb (0.35, 0.6, 0.12).trans (0.5, -0.2);
      add (D, "Two-Step Hats", "Garage UKG Hats Loop Swing", "swung 2-step closed hats with ghost notes", p); }
    { auto p = loop ("Hat Open", 0.75); p.steps ("0090009000900090", "1", "s", {}, "1/16", 16, 0.15, true).reverb (0.4, 0.6, 0.12).trans (0.4, 0.0);
      add (D, "Offbeat Open Hats", "Garage Speed Garage Hats Loop", "open hats on every offbeat", p); }
    { auto p = loop ("Shaker", 0.7); p.steps ("3393339333933393", "1", "s", { 0, 0, 5, 0, 0, 0, 5, 0 }, "1/16", 16, 0.22, true).reverb (0.35, 0.6, 0.12).trans (0.5, -0.2);
      add (D, "Garage Shaker", "Garage Shaker Loop Swing", "a heavily swung shaker accenting the offbeats", p); }
    { auto p = loop ("Kick Thump", 0.9); p.steps ("9000900090009000", "1", "s", {}, "1/16", 16, 0.0, true).reverb (0.3, 0.7, 0.1).trans (0.5, -0.3).dist ("Tube", 0.25, 0.3);
      add (D, "Four Floor Kick", "Garage Techno Kick Loop", "a warm four-on-the-floor kick", p); }
    { auto p = loop ("Kick Thump", 0.9); p.steps ("9000000090100000", "1", "s", {}, "1/16", 16, 0.2, true).reverb (0.3, 0.7, 0.1).trans (0.5, -0.3).dist ("Tube", 0.25, 0.3);
      add (D, "Two-Step Kick", "Garage UKG Kick Loop", "the skippy 2-step kick pattern", p); }
    { auto p = loop ("Kick Thump", 0.9); p.steps ("9000009000900000", "1", "s", { 0, 0, 0, 0, 0, 0, -2 }, "1/16", 16, 0.05, true).reverb (0.35, 0.7, 0.12).trans (0.5, -0.3).dist ("Hard Clip", 0.3, 0.35);
      add (D, "Break Kick", "Breakbeat DnB Kick Loop", "a broken breakbeat kick with a clipped punch", p); }
    { auto p = loop ("Clap", 0.8); p.steps ("0000900000009000", "1", "s", {}, "1/16", 16, 0.0, true).reverb (0.6, 0.5, 0.2, 5.0).trans (0.4, 0.0);
      add (D, "Backbeat Claps", "Garage Trap Clap Loop", "claps on two and four in a short room", p); }
    { auto p = loop ("Snap", 0.8); p.steps ("0090009000900099", "1", "s", {}, "1/16", 16, 0.18, true).reverb (0.5, 0.5, 0.15, 5.0).trans (0.4, 0.0);
      add (D, "Two-Step Snaps", "Garage UKG Snap Loop", "swung 2-step snaps with a double hit", p); }
    { auto p = loop ("Rim", 0.8); p.steps ("0900090009000909", "1", "s", { 0, 0, 0, 3 }, "1/16", 16, 0.2, true).delay ("1/8 D", 0.3, 0.12).reverb (0.45, 0.6, 0.12).trans (0.4, -0.2);
      add (D, "Skippy Rims", "Garage Dark Garage Rim Loop", "skippy swung rimshots with a pitched ghost", p); }
    { auto p = loop ("Perc Tick", 0.8); p.steps ("9070907090709070", "1", "s", { 0, 0, 12, 0, 7, 0, 0, 12 }, "1/16", 16, 0.05, true).delay ("1/16 D", 0.35, 0.18).reverb (0.5, 0.5, 0.15);
      add (D, "Tuned Ticks", "Garage Techno Perc Loop", "a pitched percussion tick pattern with dotted echoes", p); }
    { auto p = loop ("Glass Hit", 0.7); p.steps ("9007009000700090", "1", "s", { 0, 0, 0, 7, 0, 0, 12, 0, 0, 0, 0, 5 }, "1/16", 16, 0.12, true).delay ("1/8 D", 0.35, 0.2).reverb (0.7, 0.5, 0.25);
      add (D, "Glass Perc Groove", "Wave Garage Perc Loop Glass", "pitched glass hits in a syncopated groove", p); }
    { auto p = loop ("Bell Strike", 0.6); p.steps ("9000700900070090", "1", "s", { 0, 0, 0, 0, 7, 0, 0, 3, 0, 0, 0, 10 }, "1/16", 16, 0.1, true).delay ("1/4 T", 0.35, 0.2).reverb (0.75, 0.45, 0.28);
      add (D, "Bell Perc Pattern", "Wave Witch House Perc Loop Bell", "a minor bell pattern with triplet echoes", p); }
    { auto p = loop ("Pluck Body", 0.75); p.steps ("9090070090900700", "1", "s", { 0, 0, 12, 0, 0, 7, 0, 0, 0, 0, 3 }, "1/16", 16, 0.15, true).delay ("1/8 D", 0.3, 0.15).reverb (0.5, 0.5, 0.15);
      add (D, "Pluck Perc Groove", "Garage Perc Loop Pluck", "a woody pitched pluck groove", p); }

    const char* F = "FX";
    { Patch p; p.noise ("White", 0.6).set (ids::osc (0, "on"), 0).filt (0, "Band Pass", 400, 0.5).env (0, 3.0, 0.5, 1.0, 1.0)
        .env (1, 3.5, 0.1, 1.0, 0.5).mod ("ENV 2", "Filter 1 Cutoff", 0.9).reverb (0.85, 0.35, 0.45, 30.0);
      add (F, "Sky Riser", "FX Riser Build Noise", "white noise lifting through a band-pass over three seconds", p); }
    { Patch p; p.an (0, "Saw", 0.7).uni (0, 7, 0.3, 1.0).filt (0, "MG Low 24", 500, 0.25).env (0, 2.5, 0.5, 1.0, 1.0)
        .env (1, 3.5, 0.1, 1.0, 0.5).mod ("ENV 2", "Osc A Pitch", 0.6).mod ("ENV 2", "Filter 1 Cutoff", 0.8).reverb (0.85, 0.4, 0.4, 20.0).stereo (1.4, true, 150.0);
      add (F, "Saw Riser", "FX Riser Build Saw", "a wide saw stack rising in pitch and brightness", p); }
    { Patch p; p.noise ("White", 0.6).set (ids::osc (0, "on"), 0).filt (0, "Low Pass 12", 300, 0.3).env (0, 0.01, 3.0, 0.0, 1.0)
        .env (1, 0.0, 3.0, 0.0, 0.5).mod ("ENV 2", "Filter 1 Cutoff", 0.9).reverb (0.85, 0.35, 0.45, 20.0);
      add (F, "Noise Downlifter", "FX Downlifter Noise", "white noise falling from bright to dark", p); }
    { auto p = loop ("Impact Boom", 0.9); p.set (ids::stepOn, 0).reverb (0.92, 0.4, 0.45, 10.0).eq (2.0, 500, -1.0, -2.0);
      add (F, "Deep Impact", "FX Impact Cinematic", "a heavy impact hit with a long tail", p); }
    { auto p = loop ("Sub Drop", 0.9); p.set (ids::stepOn, 0).reverb (0.6, 0.6, 0.18, 10.0);
      add (F, "Sub Bomb", "FX Sub Hit", "a deep sub hit", p); }
    { auto p = loop ("Reverse Swell", 0.7); p.set (ids::stepOn, 0).reverb (0.9, 0.4, 0.45, 20.0);
      add (F, "Reverse Swell", "FX Reverse Wave", "a reversed swell blooming into reverb", p); }
    { auto p = loop ("Metal Hit", 0.7); p.set (ids::stepOn, 0).delay ("1/8 D", 0.45, 0.3).reverb (0.85, 0.45, 0.4, 20.0);
      add (F, "Metal Strike", "FX Metal Hit", "a metallic hit ringing into delays and a big room", p); }
    { auto p = loop ("Glass Hit", 0.7); p.set (ids::stepOn, 0).delay ("1/4 D", 0.5, 0.3).reverb (0.92, 0.4, 0.45, 30.0);
      add (F, "Glass Shimmer", "FX Glass Wave Hit", "a glass hit shimmering into dotted delays", p); }
    { auto p = loop ("Bell Strike", 0.7); p.set (ids::stepOn, 0).reverb (0.95, 0.35, 0.5, 40.0).chorus (0.2, 0.4, 0.25);
      add (F, "Bell Strike Wash", "FX Bell Witch House", "a bell strike in an endless wash", p); }
    { Patch p; p.an (0, "Saw", 0.7).uni (0, 3, 0.2, 0.8).env (1, 0.0, 0.25, 0.0, 0.2).mod ("ENV 2", "Osc A Pitch", 1.0)
        .env (0, 0.001, 0.35, 0.0, 0.3).filt (0, "Low Pass 12", 4000, 0.2).delay ("1/8 D", 0.5, 0.3).reverb (0.7, 0.5, 0.25);
      add (F, "Laser Zap", "FX Zap", "a pitch-zapping saw laser into dotted delays", p); }
    { auto p = loop ("Wind", 0.6); p.set (ids::stepOn, 0).noise ("Pink", 0.15).filt (0, "Band Pass", 900, 0.3)
        .phaser (0.1, 0.7, 900, 0.4, 0.4).reverb (0.9, 0.4, 0.45, 30.0).comp (-30.0, 3.0, 14.0);
      add (F, "Storm Wash", "FX Wind Atmos Wave", "wind and noise washing through a slow phaser", p); }
    { auto p = loop ("Rain", 0.7); p.set (ids::stepOn, 0).filt (0, "Low Pass 12", 6000, 0.1).reverb (0.85, 0.5, 0.35, 20.0);
      add (F, "Rain Window", "FX Rain Atmos Wave", "rain against glass", p); }
    { auto p = loop ("Vinyl Crackle", 0.9); p.set (ids::stepOn, 0).noise ("Pink", 0.04).filt (0, "Low Pass 12", 5000, 0.1).reverb (0.6, 0.5, 0.2).comp (-36.0, 4.0, 18.0);
      add (F, "Vinyl Bed", "FX Vinyl Lo-Fi Atmos", "warm vinyl crackle to sit under a beat", p); }
    { auto p = loop ("Tape Hiss", 0.5); p.set (ids::stepOn, 0).filt (0, "Low Pass 12", 7000, 0.1).reverb (0.6, 0.5, 0.2).chorus (0.15, 0.4, 0.3);
      add (F, "Tape Hiss Bed", "FX Tape Lo-Fi Atmos", "soft tape hiss with a little wow", p); }
    { auto p = loop ("Air Breath", 0.6); p.set (ids::stepOn, 0).filt (0, "Band Pass", 1600, 0.3).reverb (0.92, 0.35, 0.55, 40.0);
      add (F, "Air Breath Wash", "FX Air Atmos Wave", "breath through a band-pass into a huge room", p); }
    { Patch p; p.an (0, "Sine", 0.8).sub ("Sine -2", 0.5).noise ("Dark", 0.2).filt (0, "Low Pass 12", 300, 0.2).env (0, 0.002, 2.5, 0.0, 2.5)
        .dist ("Tape", 0.4, 0.5).reverb (0.95, 0.4, 0.45, 20.0).env (1, 0.0, 0.4, 0.0, 0.3).mod ("ENV 2", "Osc A Pitch", 0.8);
      add (F, "Trailer Boom", "FX Cinematic Boom", "a sub boom with a pitch drop and dark noise into a huge reverb", p); }
}
