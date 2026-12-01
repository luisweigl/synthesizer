#include <Arduino.h>
#include <Audio.h>
#include <USBHost_t36.h>
#include <Wire.h>
#include <cmath>

// USB MIDI Host
USBHost usbHost;
MIDIDevice midi(usbHost);

// Audio
AudioSynthWaveformSine sine;
AudioOutputI2S audioOut;
AudioControlSGTL5000 codec;

AudioConnection patchLeft(sine, 0, audioOut, 0);
AudioConnection patchRight(sine, 0, audioOut, 1);

int activeNote = -1;

float midiToFrequency(uint8_t note) { return 440.0f * powf(2.0f, (note - 69) / 12.0f); }

void noteOff(uint8_t channel, uint8_t note, uint8_t velocity) {
    if (activeNote == note) {
        sine.amplitude(0.0f);
        activeNote = -1;
    }
}

void noteOn(uint8_t channel, uint8_t note, uint8_t velocity) {
    if (velocity == 0) {
        noteOff(channel, note, velocity);
        return;
    }

    activeNote = note;

    float frequency = midiToFrequency(note);
    float amplitude = 0.3f * velocity / 127.0f;

    sine.frequency(frequency);
    sine.amplitude(amplitude);

    Serial.print("Note: ");
    Serial.print(note);
    Serial.print(" | Frequency: ");
    Serial.println(frequency);
}

void setup() {
    Serial.begin(115200);

    AudioMemory(12);

    codec.enable();
    codec.volume(0.3f);

    sine.amplitude(0.0f);

    usbHost.begin();

    midi.setHandleNoteOn(noteOn);
    midi.setHandleNoteOff(noteOff);
}

void loop() {
    usbHost.Task();
    midi.read();
}