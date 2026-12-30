# FMOD API

Lets [Amethyst](https://amethyst.boomlings.net) mods use FMOD in Boomlings: play sounds, put effects on the game's music, and follow the beat. By itself it does nothing.

Needs Boomlings 2.21 or newer.

## Use it in your mod

Copy `include/fmod-api.hpp` into your `src` folder, and add this to your `mod.json` so players get this mod along with yours:

```json
"dependencies": { "amethyst.fmod-api": "1.0.0" }
```

```cpp
#include "fmod-api.hpp"
using namespace amethyst;
using namespace cocos2d;

AMETHYST_MOD {
    hook<bool(MenuLayer*)>("MenuLayer::init", [](auto original, MenuLayer* self) {
        if (!original(self)) return false;
        auto* system = fmod::system();
        if (!system) return true;                       // no FMOD here

        // A sound from your resources folder
        static FMOD::Sound* boom = nullptr;
        if (!boom) system->createSound("boom.ogg", FMOD_DEFAULT, &boom);
        system->playSound(boom, nullptr, false, nullptr);

        // Muffle the game's music
        static FMOD::DSP* muffle = nullptr;
        if (!muffle && system->createDSPByType(FMOD_DSP_TYPE_LOWPASS, &muffle) == FMOD_OK) {
            muffle->setParameterFloat(FMOD_DSP_LOWPASS_CUTOFF, 600);
            fmod::music()->addDSP(FMOD_CHANNELCONTROL_DSP_HEAD, muffle);
        }
        return true;
    });

    // Do something on every beat
    on_frame([] { if (fmod::listen().beat) log("boom"); });
}
```

## What's there

The classes, names and results are FMOD's own, so [FMOD's documentation](https://www.fmod.com/docs) fits.

| | |
|---|---|
| `FMOD::System` | `createSound`, `createStream`, `createSoundFromData`, `playSound`, `createChannelGroup`, `createDSPByType`, `getVersion` |
| `FMOD::Channel` and `FMOD::ChannelGroup` | `stop`, `setPaused`, `setMute`, `setVolume`, `setPitch`, `setPan`, `isPlaying`, `addDSP`, `removeDSP`, and what reads them back. Channels also have `setPosition`, `setFrequency` and `setLoopCount` |
| `FMOD::DSP` | `setParameterFloat`, `Int` and `Bool`, `setBypass`, `setWetDryMix`, `getSpectrum`, `getMeteringInfo`, `release` |
| `FMOD::Sound` | `getLength`, `setMode`, `setLoopCount`, `setLoopPoints`, `release` |

And a few extras:

- `fmod::music()`, `fmod::effects()`, `fmod::master()`: the game's own sound
- `fmod::music_position()`, `fmod::music_length()`, `fmod::set_music_position(ms)`
- `fmod::fade(fmod::music(), 0, 2.0f)`: slide a volume over 2 seconds
- `fmod::listen()`: `level`, `bass`, `mid`, `treble`, `beat`, `beats` and the spectrum in `bins`. Every mod shares one analyser, so it costs the same however many use it

## What's different from plain FMOD

- Sounds come from your `resources` folder or from data you already have: mp3, ogg, wav or flac, 16 MB at most. Paths and links don't work.
- Sounds over a minute are always streamed, and a stream plays once at a time.
- Times are in milliseconds.
- You can only touch what your mod made, plus the three groups above. Anything else answers `FMOD_ERR_INVALID_HANDLE`.
- Your sounds follow the player's Effects volume, or Music if you play them in `fmod::music()`.
- A limiter comes last, so stacked effects can't hurt anyone's ears.
- Per mod: 128 sounds, 32 playing at once, 32 effects and 32 groups.
- When a mod is turned off, its sounds and effects go away and the game's volume, pitch and pan go back to normal.

## Build it

With the Amethyst SDK next to this folder, run `python ../Amethyst-SDK/amethyst.py build` in here.

FMOD is made by Firelight Technologies Pty Ltd. This mod contains no FMOD code: the game does. Boomlings was created by RobTop Games. This is fan-made and isn't run or endorsed by RobTop or Firelight.
