/*
 * Minimal orbisAudio.h stub for OpenOrbis toolchain
 * Provides audio functionality
 */

#ifndef ORBIS_AUDIO_H
#define ORBIS_AUDIO_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

// Audio sample type (16-bit signed integer)
typedef int16_t OrbisAudioSample;

// Audio channel identifiers
#define ORBISAUDIO_CHANNEL_MAIN 0
#define ORBISAUDIO_CHANNEL_BGM  1
#define ORBISAUDIO_CHANNEL_VOICE 2
#define ORBISAUDIO_CHANNEL_SYSTEM 3

// Audio format constants
#define ORBISAUDIO_FORMAT_S16_STEREO     0x1100
#define ORBISAUDIO_FORMAT_S16_MONO       0x1000
#define ORBISAUDIO_FORMAT_FLOAT_STEREO   0x1101
#define ORBISAUDIO_FORMAT_FLOAT_MONO     0x1001

// Audio functions
int orbisAudioInit(void);
void orbisAudioFinish(void);

int orbisAudioInitChannel(int channel, int bufferSize, int sampleRate, int format);
int orbisAudioReleaseChannel(int channel);

int orbisAudioGetHandle(int channel);
// Callback function type: void callback(OrbisAudioSample* buffer, unsigned int length, void* userdata)
typedef void (*OrbisAudioCallback)(OrbisAudioSample* buffer, unsigned int length, void* userdata);
int orbisAudioSetCallback(int channel, OrbisAudioCallback callback, void* userdata);
int orbisAudioRemoveCallback(int channel);

int orbisAudioPause(int channel);
int orbisAudioResume(int channel);

int orbisAudioWrite(int channel, const void* buffer, size_t size);
int orbisAudioGetBuffered(int channel);
int orbisAudioGetFree(int channel);

// sceAudioOutOutput stub (used for MP3 playback)
int sceAudioOutOutput(int handle, void* buffer);

#ifdef __cplusplus
}
#endif

#endif // ORBIS_AUDIO_H