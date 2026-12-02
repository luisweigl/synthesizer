#include "Presets.h"
#include "SynthAudio.h"
#include "synth.hpp"
#include <Arduino.h>
#include <Audio.h>
#include <Bounce2.h>
#include <LiquidCrystal.h>
#include <USBHost_t36.h>
#include <cmath>

// Synthesizer
Synthesizer synth(AUDIO_SAMPLE_RATE_EXACT);

// Audio
SynthAudio synthAudio(synth);
AudioOutputI2S audioOut;
AudioControlSGTL5000 codec;

AudioConnection left(synthAudio, 0, audioOut, 0);
AudioConnection right(synthAudio, 0, audioOut, 1);

// MIDI
USBHost usbHost;
MIDIDevice midi(usbHost);

// RS, E, D4, D5, D6, D7
LiquidCrystal lcd(32, 31, 30, 29, 28, 27);

Bounce buttonUp;
Bounce buttonDown;
constexpr uint8_t BUTTON_UP = 12;
constexpr uint8_t BUTTON_DOWN = 11;

constexpr uint8_t RELEASE_POT = A17;   // Pin 41
constexpr uint8_t DETUNE_POT = A16;    // Pin 40
constexpr uint8_t RESONANCE_POT = A15; // Pin 39
constexpr uint8_t CUTOFF_POT = A14;    // Pin 38
constexpr uint32_t POT_POLL_MS = 10;
constexpr float POT_MOVEMENT_THRESHOLD = 0.01f;
uint32_t lastPotPoll = 0;
float lastReleasePot = 0.0f;
float lastDetunePot = 0.0f;
float lastResonancePot = 0.0f;
float lastCutoffPot = 0.0f;

int currentPreset = 0;

// Normalize the 12-bit ADC reading to 0.0–1.0.
float readPoti(uint8_t pin) {
    return analogRead(pin) / 4095.0f;
}

bool potiMoved(uint8_t pin, float &lastValue) {
    const float value = readPoti(pin);
    if (std::abs(value - lastValue) < POT_MOVEMENT_THRESHOLD) {
        return false;
    }
    lastValue = value;
    return true;
}

void updatePotis() {
    const bool releaseMoved = potiMoved(RELEASE_POT, lastReleasePot);
    const bool detuneMoved = potiMoved(DETUNE_POT, lastDetunePot);
    const bool resonanceMoved = potiMoved(RESONANCE_POT, lastResonancePot);
    const bool cutoffMoved = potiMoved(CUTOFF_POT, lastCutoffPot);
    if (!releaseMoved && !detuneMoved && !resonanceMoved && !cutoffMoved) {
        return;
    }

    // Logarithmic frequency mapping gives more control over the low end.
    const float cutoff = 20.0f * std::pow(1000.0f, lastCutoffPot);

    AudioNoInterrupts();
    if (releaseMoved) {
        synth.setRelease(0.01f + lastReleasePot * 2.99f);
    }
    if (detuneMoved) {
        synth.setDetune(OSC2, -50.0f + lastDetunePot * 100.0f);
    }
    if (resonanceMoved) {
        synth.setResonance(lastResonancePot);
    }
    if (cutoffMoved) {
        synth.setCutoff(cutoff);
    }
    AudioInterrupts();
}

void changePreset(int index) {
    AudioNoInterrupts();
    presets::applyPreset(synth, index);
    AudioInterrupts();
    currentPreset = index;

    // Keep the preset's values until each knob is moved from this position.
    lastReleasePot = readPoti(RELEASE_POT);
    lastDetunePot = readPoti(DETUNE_POT);
    lastResonancePot = readPoti(RESONANCE_POT);
    lastCutoffPot = readPoti(CUTOFF_POT);

    lcd.setCursor(0, 1);
    lcd.print("                ");
    lcd.setCursor(0, 1);
    if (index + 1 < 10) {
        lcd.print('0');
    }
    lcd.print(index + 1);
    lcd.print(' ');
    lcd.print(presets::presets[index].name);

    Serial.print("Preset ");
    Serial.print(index + 1);
    Serial.print(": ");
    Serial.println(presets::presets[index].name);
}

void handleNoteOn(uint8_t channel, uint8_t note, uint8_t velocity) {
    AudioNoInterrupts();

    if (velocity == 0) {
        synth.noteOff(note);
    } else {
        synth.noteOn(note, velocity);
    }

    AudioInterrupts();
}

void handleNoteOff(uint8_t channel, uint8_t note, uint8_t velocity) {
    AudioNoInterrupts();
    synth.noteOff(note);
    AudioInterrupts();
}

void setup() {
    Serial.begin(115200);

    lcd.begin(16, 2);

    lcd.setCursor(0, 0);
    lcd.print("SYNTHESIZER");

    buttonUp.attach(BUTTON_UP, INPUT_PULLUP);
    buttonDown.attach(BUTTON_DOWN, INPUT_PULLUP);

    analogReadResolution(12);
    pinMode(RELEASE_POT, INPUT);
    pinMode(DETUNE_POT, INPUT);
    pinMode(RESONANCE_POT, INPUT);
    pinMode(CUTOFF_POT, INPUT);

    // Audio initialization
    AudioMemory(16);

    changePreset(0);

    codec.enable();
    codec.volume(0.5f);

    // MIDI initialization
    usbHost.begin();

    midi.setHandleNoteOn(handleNoteOn);
    midi.setHandleNoteOff(handleNoteOff);
}

void loop() {
    usbHost.Task();

    while (midi.read()) {
    }

    buttonUp.update();
    if (buttonUp.fell()) {
        Serial.println("Button UP pressed");
        if (currentPreset + 1 < static_cast<int>(presets::presets.size())) {
            changePreset(currentPreset + 1);
        }
    }

    buttonDown.update();
    if (buttonDown.fell()) {
        Serial.println("Button DOWN pressed");
        if (currentPreset > 0) {
            changePreset(currentPreset - 1);
        }
    }

    const uint32_t now = millis();
    if (now - lastPotPoll >= POT_POLL_MS) {
        lastPotPoll = now;
        updatePotis();
    }
}
