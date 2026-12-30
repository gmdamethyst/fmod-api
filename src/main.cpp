#include "../include/fmod-api.hpp"
#include <algorithm>
using namespace amethyst;
using namespace cocos2d;

static fmod::Analysis now;
static FMOD::DSP* fft = nullptr;
static int unused = 0;
static float usual = 0;          
static int rest = 0;

static float band(float from, float to) {
    float most = 0; for (int i = (int)(from / now.hz_per_bin) + 1; i <= (int)(to / now.hz_per_bin) && i < 512; i++) most = std::max(most, now.bins[i]); return most;
}
struct Range { float top = 0; float of(float v) { top = std::max({v, top * 0.9995f, 0.01f}); return v / top; } };   // 1 is the loudest it has been lately
static Range r_level, r_bass, r_mid, r_treble;
static float ease(float was, float is) { return is > was ? is : was + (is - was) * 0.15f; } 

static void stop() { if (fft) fft->release(); fft = nullptr; usual = 0; int beats = now.beats; now = {}; now.beats = beats; }
static void measure() {
    if (!fft) return;
    if (++unused > 300) { stop(); return; } 
    int got = 0; if (fft->getSpectrum(now.bins, 512, &got) != FMOD_OK || !got) return;
    float bass = band(20, 160), rms = 0, peak = 0; fft->getMeteringInfo(&rms, &peak);
    now.level = ease(now.level, r_level.of(rms)); now.bass = ease(now.bass, r_bass.of(bass)); now.mid = ease(now.mid, r_mid.of(band(160, 2000))); now.treble = ease(now.treble, r_treble.of(band(2000, 12000)));
    if (rest) rest--;
    now.beat = !rest && bass > 0.02f && bass > usual * 1.35f; if (now.beat) { now.beats++; rest = 12; }
    usual += (bass - usual) * 0.04f;
}
static const fmod::Analysis* listen() {
    unused = 0;
    if (!fft) if (auto* s = fmod::system(); s && s->createDSPByType(FMOD_DSP_TYPE_FFT, &fft) == FMOD_OK) {
        fft->setParameterInt(FMOD_DSP_FFT_WINDOWSIZE, 1024); if (fmod::music()->addDSP(FMOD_CHANNELCONTROL_DSP_TAIL, fft) != FMOD_OK) stop();
    }
    return &now;
}

AMETHYST_MOD {
    static fmod::Provider mine = {fmod::MAGIC, listen};
    static int tell = 0;
    on_frame([] { measure(); if (tell && !--tell) alert("FMOD API", "Some of your mods need <cy>Boomlings 2.21</c> or newer to use sound."); });
    hook<bool(MenuLayer*)>("MenuLayer::init", [](auto original, MenuLayer* self) {
        if (auto* g = (CCNode*)GameSoundManager::sharedManager(); g && !g->getUserData()) g->setUserData(&mine);   // before other mods' menu code runs
        bool ok = original(self);
        static bool told = false; if (ok && !told && !fmod::available()) { told = true; tell = 90; }   // once the menu has tung tung tung saur in
        return ok;
    });
}
