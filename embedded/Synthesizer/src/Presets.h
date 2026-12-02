#pragma once

#include "synth.hpp"
#include <array>

namespace presets {

struct OscillatorPreset {
    Waveform waveform;
    int octave;
    float detune;
    float level;
};

struct Preset {
    const char *name;
    std::array<OscillatorPreset, 2> oscillators;
    float cutoff;
    float resonance;
    float attack;
    float decay;
    float sustain;
    float release;
    float volume;
};

inline constexpr std::array<Preset, 6> presets{{
    // Funky, resonant analog bass
    {"Rubber Bass",
     {{{Pulse, -1, 0.0f, 0.45f}, {Sine, -2, 0.0f, 0.40f}}},
     850.0f,
     0.42f,
     0.003f,
     0.16f,
     0.45f,
     0.08f,
     0.48f},

    // Metallic, percussive bell
    {"Bell Pluck",
     {{{Triangle, 0, 0.0f, 0.55f}, {Sine, 2, 3.0f, 0.30f}}},
     6500.0f,
     0.0f,
     0.002f,
     0.65f,
     0.0f,
     0.22f,
     0.60f},

    // Cinematic, lush analog pad
    {"Blade Runner",
     {{{Sawtooth, 0, -13.0f, 0.42f}, {Sawtooth, 0, 13.0f, 0.42f}}},
     1250.0f,
     0.22f,
     1.40f,
     1.20f,
     0.80f,
     2.80f,
     0.38f},

    // Singing, vintage fusion lead
    {"Fusion Lead",
     {{{Pulse, 0, -4.0f, 0.55f}, {Triangle, 0, 4.0f, 0.35f}}},
     2400.0f,
     0.30f,
     0.025f,
     0.25f,
     0.85f,
     0.18f,
     0.48f},

    // Soft electric piano-like sound
    {"Soft Keys",
     {{{Triangle, 0, 0.0f, 0.50f}, {Sine, 1, 0.0f, 0.22f}}},
     3200.0f,
     0.03f,
     0.006f,
     0.45f,
     0.35f,
     0.45f,
     0.56f},

    // Dark, slightly haunting organ
    {"Dark Organ",
     {{{Sine, -1, 0.0f, 0.60f}, {Pulse, 1, 2.0f, 0.24f}}},
     2800.0f,
     0.12f,
     0.008f,
     0.10f,
     1.0f,
     0.15f,
     0.48f},
}};

inline void applyPreset(Synthesizer &synth, int index) {
    const Preset &preset = presets[index];
    for (int i = 0; i < 2; ++i) {
        const auto osc = static_cast<OscillatorId>(i);
        const auto &settings = preset.oscillators[i];
        synth.setWaveform(osc, settings.waveform);
        synth.setOctave(osc, settings.octave);
        synth.setDetune(osc, settings.detune);
        synth.setOscillatorLevel(osc, settings.level);
    }
    synth.setCutoff(preset.cutoff);
    synth.setResonance(preset.resonance);
    synth.setAttack(preset.attack);
    synth.setDecay(preset.decay);
    synth.setSustain(preset.sustain);
    synth.setRelease(preset.release);
    synth.setMasterVolume(preset.volume);
}

} // namespace presets
