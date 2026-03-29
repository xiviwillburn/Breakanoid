#pragma once
#include <format>
#include <map>
#include <vector>
#include <SDL3/SDL_audio.h>

struct AudioObject
{
    Uint8* audio{nullptr};
    Uint32 length{0};
    Uint32 position{0};
    int active{0};
};

struct SoundBankEntry
{
    Uint8* audio{nullptr};
    Uint32 length{0};
};

enum SOUND_TYPE
{
    SND_BRICK_BREAK = 0,
    SND_BALL_FALL,
    SND_BALL_SPAWN,
    SND_BALL_BOUNCE,
    SND_BALL_LAUNCH,
    SND_START_GAME,
    SND_POWER_UP_GET
};

struct SoundBank
{
    std::map<SOUND_TYPE, SoundBankEntry> data =
    {
        {SND_BRICK_BREAK, SoundBankEntry{}},
        {SND_BALL_FALL, SoundBankEntry{}},
        {SND_BALL_SPAWN, SoundBankEntry{}},
        {SND_BALL_BOUNCE, SoundBankEntry{}},
        {SND_BALL_LAUNCH, SoundBankEntry{}},
        {SND_START_GAME, SoundBankEntry{}},
        {SND_POWER_UP_GET, SoundBankEntry{}}
    };
};

class AudioEngine
{
    static constexpr const char* BANK_DIR = "assets/sfx/";
    std::vector<std::pair<const char*, SOUND_TYPE>> BANK_LOAD_DATA =
    {
        {"assets/sfx/slap.wav", SND_BRICK_BREAK},
        {"assets/sfx/fail.wav", SND_BALL_FALL},
        {"assets/sfx/jump.wav", SND_BALL_SPAWN},
        {"assets/sfx/bounce.wav", SND_BALL_BOUNCE},
        {"assets/sfx/collect2.wav", SND_BALL_LAUNCH},
        {"assets/sfx/hop.wav", SND_START_GAME},
        {"assets/sfx/bonus.wav", SND_POWER_UP_GET}
    };
    static constexpr int MAX_AUDIO_OBJECTS{15};

    int _inUseObjects{0};
    SoundBank _soundBank;
    inline static SDL_AudioDeviceID _audioDevice = 0;
    SDL_AudioStream* _stream{nullptr};
    SDL_AudioSpec _spec{
        SDL_AUDIO_S16,
        2,
        22050 // all my wavs are sampled to this
    };
    std::vector<AudioObject> _sounds;
public:
    AudioEngine() = default;
    ~AudioEngine() = default;

    AudioEngine(const AudioEngine&) = delete;
    AudioEngine& operator=(const AudioEngine&) = delete;
    AudioEngine(AudioEngine&&) = delete;
    AudioEngine& operator=(AudioEngine&&) = delete;

    void Update();
    void PlayOne(SOUND_TYPE sound);
    int Init();
    void Close() const;

    bool enabled{true};
};
