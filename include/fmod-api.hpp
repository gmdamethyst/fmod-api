#pragma once
#include <amethyst.hpp>

enum FMOD_RESULT { FMOD_OK = 0, FMOD_ERR_CHANNEL_STOLEN = 3, FMOD_ERR_DSP_NOTFOUND = 9, FMOD_ERR_DSP_TYPE = 12, FMOD_ERR_FILE_NOTFOUND = 18, FMOD_ERR_FORMAT = 19, FMOD_ERR_INVALID_HANDLE = 30,
    FMOD_ERR_INVALID_PARAM = 31, FMOD_ERR_MEMORY = 38, FMOD_ERR_TOOMANYCHANNELS = 64, FMOD_ERR_UNINITIALIZED = 67 };
typedef uint32_t FMOD_MODE;
constexpr FMOD_MODE FMOD_DEFAULT = 0, FMOD_LOOP_OFF = 1, FMOD_LOOP_NORMAL = 2, FMOD_LOOP_BIDI = 4, FMOD_CREATESTREAM = 0x80;
enum FMOD_CHANNELCONTROL_DSP_INDEX { FMOD_CHANNELCONTROL_DSP_HEAD = -1, FMOD_CHANNELCONTROL_DSP_FADER = -2, FMOD_CHANNELCONTROL_DSP_TAIL = -3 };
enum FMOD_DSP_TYPE { FMOD_DSP_TYPE_OSCILLATOR = 2, FMOD_DSP_TYPE_LOWPASS = 3, FMOD_DSP_TYPE_HIGHPASS = 5, FMOD_DSP_TYPE_ECHO = 6, FMOD_DSP_TYPE_FADER = 7, FMOD_DSP_TYPE_FLANGE = 8, FMOD_DSP_TYPE_DISTORTION = 9,
    FMOD_DSP_TYPE_NORMALIZE = 10, FMOD_DSP_TYPE_LIMITER = 11, FMOD_DSP_TYPE_PITCHSHIFT = 13, FMOD_DSP_TYPE_CHORUS = 14, FMOD_DSP_TYPE_COMPRESSOR = 16, FMOD_DSP_TYPE_SFXREVERB = 17, FMOD_DSP_TYPE_LOWPASS_SIMPLE = 18,
    FMOD_DSP_TYPE_DELAY = 19, FMOD_DSP_TYPE_TREMOLO = 20, FMOD_DSP_TYPE_HIGHPASS_SIMPLE = 23, FMOD_DSP_TYPE_PAN = 24, FMOD_DSP_TYPE_THREE_EQ = 25, FMOD_DSP_TYPE_FFT = 26, FMOD_DSP_TYPE_MULTIBAND_EQ = 32 };
// The parameters people use most. Others work by their number in FMOD's documentation.
enum { FMOD_DSP_OSCILLATOR_TYPE = 0 /* int */, FMOD_DSP_OSCILLATOR_RATE = 1, FMOD_DSP_LOWPASS_CUTOFF = 0, FMOD_DSP_LOWPASS_RESONANCE = 1, FMOD_DSP_HIGHPASS_CUTOFF = 0, FMOD_DSP_ECHO_DELAY = 0, FMOD_DSP_ECHO_WETLEVEL = 3, FMOD_DSP_DISTORTION_LEVEL = 0,
    FMOD_DSP_PITCHSHIFT_PITCH = 0, FMOD_DSP_SFXREVERB_DECAYTIME = 0, FMOD_DSP_SFXREVERB_WETLEVEL = 11, FMOD_DSP_SFXREVERB_DRYLEVEL = 12, FMOD_DSP_THREE_EQ_LOWGAIN = 0, FMOD_DSP_THREE_EQ_MIDGAIN = 1, FMOD_DSP_THREE_EQ_HIGHGAIN = 2,
    FMOD_DSP_FFT_WINDOWSIZE = 0 /* int */, FMOD_DSP_FLANGE_RATE = 2, FMOD_DSP_TREMOLO_FREQUENCY = 0, FMOD_DSP_TREMOLO_DEPTH = 1 };

#define FMOD_DOOR(name, ...) { static void* f = am_find("fmod:" name); return f ? (FMOD_RESULT)amethyst::call_at<int>(f, ##__VA_ARGS__) : FMOD_ERR_UNINITIALIZED; }
#define FMOD_ASK(name) { uint32_t v = 0; static void* f = am_find("fmod:" name); FMOD_RESULT r = f ? (FMOD_RESULT)amethyst::call_at<int>(f, this, &v) : FMOD_ERR_UNINITIALIZED; *out = v != 0; return r; }
namespace FMOD {
struct Sound {   // you never make or delete these yourself: they're number
    FMOD_RESULT release() FMOD_DOOR("Sound_Release", this)
    FMOD_RESULT getLength(unsigned* ms) FMOD_DOOR("Sound_GetLength", this, ms)
    FMOD_RESULT setMode(FMOD_MODE loop) FMOD_DOOR("Sound_SetMode", this, loop)
    FMOD_RESULT setLoopCount(int n) FMOD_DOOR("Sound_SetLoopCount", this, n)   // -1 forever
    FMOD_RESULT setLoopPoints(unsigned startMs, unsigned endMs) FMOD_DOOR("Sound_SetLoopPoints", this, startMs, endMs)
};
struct DSP {
    FMOD_RESULT release() FMOD_DOOR("DSP_Release", this)   // also takes it off whatever it's on
    FMOD_RESULT setParameterFloat(int i, float v) FMOD_DOOR("DSP_SetParameterFloat", this, i, v)   // kept inside the effect's own limits
    FMOD_RESULT setParameterInt(int i, int v) FMOD_DOOR("DSP_SetParameterInt", this, i, v)
    FMOD_RESULT setParameterBool(int i, bool v) FMOD_DOOR("DSP_SetParameterBool", this, i, (int)v)
    FMOD_RESULT getParameterFloat(int i, float* out) FMOD_DOOR("DSP_GetParameterFloat", this, i, out)
    FMOD_RESULT getParameterInt(int i, int* out) FMOD_DOOR("DSP_GetParameterInt", this, i, out)
    FMOD_RESULT getParameterBool(int i, bool* out) { int v = 0; static void* f = am_find("fmod:DSP_GetParameterBool"); FMOD_RESULT r = f ? (FMOD_RESULT)amethyst::call_at<int>(f, this, i, &v) : FMOD_ERR_UNINITIALIZED; *out = v != 0; return r; }
    FMOD_RESULT getNumParameters(int* out) FMOD_DOOR("DSP_GetNumParameters", this, out)
    FMOD_RESULT setBypass(bool on) FMOD_DOOR("DSP_SetBypass", this, (int)on)
    FMOD_RESULT getBypass(bool* out) FMOD_ASK("DSP_GetBypass")
    FMOD_RESULT setWetDryMix(float prewet, float postwet, float dry) FMOD_DOOR("DSP_SetWetDryMix", this, prewet, postwet, dry)
    FMOD_RESULT getSpectrum(float* bins, int size, int* got) FMOD_DOOR("DSP_GetSpectrum", this, bins, size, got)   // FFT only
    FMOD_RESULT getMeteringInfo(float* rms, float* peak) FMOD_DOOR("DSP_GetMetering", this, rms, peak)
};
struct ChannelControl {   // a Channel or a ChannelGroup
    FMOD_RESULT stop() FMOD_DOOR("Control_Stop", this)
    FMOD_RESULT setPaused(bool on) FMOD_DOOR("Control_SetPaused", this, (int)on)
    FMOD_RESULT getPaused(bool* out) FMOD_ASK("Control_GetPaused")
    FMOD_RESULT setMute(bool on) FMOD_DOOR("Control_SetMute", this, (int)on)
    FMOD_RESULT getMute(bool* out) FMOD_ASK("Control_GetMute")
    FMOD_RESULT setVolume(float v) FMOD_DOOR("Control_SetVolume", this, v)   // 0 to 4
    FMOD_RESULT getVolume(float* out) FMOD_DOOR("Control_GetVolume", this, out)
    FMOD_RESULT setPitch(float v) FMOD_DOOR("Control_SetPitch", this, v)   // speed too. For pitch alone use FMOD_DSP_TYPE_PITCHSHIFT
    FMOD_RESULT getPitch(float* out) FMOD_DOOR("Control_GetPitch", this, out)
    FMOD_RESULT setPan(float v) FMOD_DOOR("Control_SetPan", this, v)   // -1 left, 1 right
    FMOD_RESULT isPlaying(bool* out) FMOD_ASK("Control_IsPlaying")
    FMOD_RESULT addDSP(int index, DSP* dsp) FMOD_DOOR("Control_AddDSP", this, index, dsp)
    FMOD_RESULT removeDSP(DSP* dsp) FMOD_DOOR("Control_RemoveDSP", this, dsp)
};
struct Channel : ChannelControl {
    FMOD_RESULT setPosition(unsigned ms) FMOD_DOOR("Channel_SetPosition", this, ms)
    FMOD_RESULT getPosition(unsigned* ms) FMOD_DOOR("Channel_GetPosition", this, ms)
    FMOD_RESULT setFrequency(float hz) FMOD_DOOR("Channel_SetFrequency", this, hz)
    FMOD_RESULT getFrequency(float* hz) FMOD_DOOR("Channel_GetFrequency", this, hz)
    FMOD_RESULT setLoopCount(int n) FMOD_DOOR("Channel_SetLoopCount", this, n)
};
struct ChannelGroup : ChannelControl {
    FMOD_RESULT release() FMOD_DOOR("ChannelGroup_Release", this)   // only groups you made
    FMOD_RESULT getNumChannels(int* out) FMOD_DOOR("ChannelGroup_GetNumChannels", this, out)
};
struct System {
    FMOD_RESULT getVersion(unsigned* out) FMOD_DOOR("System_GetVersion", out)
    FMOD_RESULT createSound(const char* resource, FMOD_MODE mode, Sound** out) FMOD_DOOR("System_CreateSound", resource, mode, out)
    FMOD_RESULT createStream(const char* resource, FMOD_MODE mode, Sound** out) { return createSound(resource, mode | FMOD_CREATESTREAM, out); }
    // A whole mp3, ogg, wav or flac file you already have, for example from a download
    FMOD_RESULT createSoundFromData(const void* data, uint32_t size, FMOD_MODE mode, Sound** out) FMOD_DOOR("System_CreateSoundData", data, size, mode, out)
    FMOD_RESULT playSound(Sound* sound, ChannelGroup* group, bool paused, Channel** out) { static Channel* none; static void* f = am_find("fmod:System_PlaySound"); return f ? (FMOD_RESULT)amethyst::call_at<int>(f, sound, group, (int)paused, out ? out : &none) : FMOD_ERR_UNINITIALIZED; }
    FMOD_RESULT createChannelGroup(const char* name, ChannelGroup** out, ChannelGroup* like = nullptr) FMOD_DOOR("System_CreateChannelGroup", name, like, out)   // like fmod::music(): follows the Music volume
    FMOD_RESULT createDSPByType(FMOD_DSP_TYPE type, DSP** out) FMOD_DOOR("System_CreateDSPByType", (int)type, out)
};
}
#undef FMOD_DOOR
#undef FMOD_ASK

namespace fmod {
inline bool available() { static const bool yes = am_find("fmod:System_PlaySound") != nullptr; return yes; }
inline FMOD::System* system() { return available() ? (FMOD::System*)1 : nullptr; }
// The game's own sound. Volume here goes on top of the player's Music and Effects settings.
inline FMOD::ChannelGroup* master() { return available() ? (FMOD::ChannelGroup*)0x30000001 : nullptr; }
inline FMOD::ChannelGroup* music() { return available() ? (FMOD::ChannelGroup*)0x30000002 : nullptr; }
inline FMOD::ChannelGroup* effects() { return available() ? (FMOD::ChannelGroup*)0x30000003 : nullptr; }
// Where the current song is, in milliseconds. -1 if there is none.
inline int music_position() { unsigned v = 0; void* f = am_find("fmod:Music_GetPosition"); return f && !amethyst::call_at<int>(f, &v) ? (int)v : -1; }
inline int music_length() { unsigned v = 0; void* f = am_find("fmod:Music_GetLength"); return f && !amethyst::call_at<int>(f, &v) ? (int)v : -1; }
inline bool set_music_position(unsigned ms) { void* f = am_find("fmod:Music_SetPosition"); return f && !amethyst::call_at<int>(f, ms); }
extern "C" int fmod_api_clock(int, int32_t*) __asm__("clock_gettime");   // the compiler's own time functions don't exist here
inline uint32_t milliseconds() { int32_t t[2]; fmod_api_clock(1, t); return (uint32_t)t[0] * 1000u + (uint32_t)t[1] / 1000000u; }
// Slides the volume to `to`, then calls done. Starting another on the same thing replaces the first.
inline void fade(FMOD::ChannelControl* what, float to, float seconds, std::function<void()> done = nullptr) {
    struct Fade { FMOD::ChannelControl* what; float from, to; uint32_t start, length; std::function<void()> done; }; static std::vector<Fade>* all = nullptr; if (!what) return;
    if (!all) { all = new std::vector<Fade>; amethyst::on_frame([] { uint32_t t = milliseconds(); std::vector<std::function<void()>> over;
        for (size_t i = 0; i < all->size();) { auto& f = (*all)[i]; float k = f.length ? (float)(t - f.start) / (float)f.length : 1; if (k > 1) k = 1; bool gone = f.what->setVolume(f.from + (f.to - f.from) * k) != FMOD_OK; if (k >= 1 || gone) { if (f.done) over.push_back(std::move(f.done)); all->erase(all->begin() + i); } else i++; }
        for (auto& f : over) f(); }); }
    for (size_t i = 0; i < all->size(); i++) if ((*all)[i].what == what) { all->erase(all->begin() + i); break; }
    float from = 1; what->getVolume(&from); all->push_back({what, from, to, milliseconds(), (uint32_t)(seconds * 1000), std::move(done)});
}

struct Analysis {
    float level = 0, bass = 0, mid = 0, treble = 0;   // 0 to 1, where 1 is the loudest it has been lately
    bool beat = false;                                // true for one frame on a bass hit
    int beats = 0;                                    // counts up with every beat
    float bins[512] = {};                             // the spectrum, bin i is i * hz_per_bin
    float hz_per_bin = 46.875f;
};
struct Provider { uint32_t magic; const Analysis* (*listen)(); };   // left on the GameSoundManager
constexpr uint32_t MAGIC = 0x464d4150;
// call it every frame you want it.
inline const Analysis& listen() {
    static const Analysis nothing; auto* g = GameSoundManager::sharedManager(); auto* p = g ? (Provider*)((cocos2d::CCNode*)g)->getUserData() : nullptr; return p && p->magic == MAGIC ? *p->listen() : nothing;
}
}
