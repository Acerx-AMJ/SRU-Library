#pragma once
#include <raylib.h>
#include <string>

// Set/get pitch and volume. Default min pitch is 0.925, max pitch is
// 1.075 and default volume is 1.0. Volume is in range [0; 1].
void setSoundPitch(float pitch);
void setSoundPitch(float min, float max);
void setSoundPitchMin(float pitch);
void setSoundPitchMax(float pitch);
void setSoundVolume(float volume);

float getSoundPitchMin();
float getSoundPitchMax();
float getSoundVolume();

// Retrieves the sound pool from the asset manager if it exists and
// plays a random sound. If no pitch or volume is supplied, then
// random pitch and default volume are used instead.
void playSound(const std::string &name);
void playSound(const std::string &name, float pitch, float volume);

// Plays a sound. If no pitch or volume is supplied, then random pitch
// and default volume are used.
void playRawSound(Sound sound);
void playRawSound(Sound sound, float pitch, float volume);
