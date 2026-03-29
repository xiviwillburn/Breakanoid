#include "AudioEngine.h"
#include <filesystem>
#include <iostream>
#include <SDL3/SDL_filesystem.h>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_oldnames.h>


void AudioEngine::Update()
{
    if (!enabled)
    {
        return;
    }
    Uint8 buffer[4096 * 4]{}; // arbitrary buffer size, found this with trial and error
    Uint32 total{0}; // make sure we don't pass garbage
    while (SDL_GetAudioStreamAvailable(_stream) < sizeof(buffer))
    {
        for (int i = 0; i < MAX_AUDIO_OBJECTS; i++)
        {
            AudioObject* s = &_sounds[i];
            if (!s->active) continue;

            Uint32 remaining = s->length - s->position;
            Uint32 to_copy = remaining > sizeof(buffer) ? sizeof(buffer) : remaining;

            SDL_MixAudio(buffer, s->audio + s->position, _spec.format, to_copy, 0.15f);

            s->position += to_copy;
            if (to_copy > total)
            {
                total = to_copy;
            }
            if (s->position >= s->length)
            {
                s->active = 0;
            }
        }

        SDL_PutAudioStreamData(_stream, buffer, sizeof(buffer));
    }
}


void AudioEngine::PlayOne(const SOUND_TYPE sound)
{
    for (int i = 0; i < MAX_AUDIO_OBJECTS; i++)
    {
        if (!_sounds[i].active)
        {
            _sounds[i].audio = _soundBank.data[sound].audio;
            _sounds[i].length = _soundBank.data[sound].length;
            _sounds[i].position = 0;
            _sounds[i].active = 1;
            return;
        }
    }
}


int AudioEngine::Init()
{
    if (!SDL_Init(SDL_INIT_AUDIO))
    {
        std::cerr << "Couldn't initialize SDL_AUDIO: " << SDL_GetError() << std::endl;
        return 1;
    }

    _audioDevice = SDL_OpenAudioDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &_spec);
    SDL_BindAudioStream(_audioDevice, _stream);

    if (_audioDevice == 0)
    {
        std::cerr << "Couldn't open audio device: " << SDL_GetError() << std::endl;
        return 1;
    }

    _stream = SDL_CreateAudioStream(&_spec, &_spec);

    if (!_stream)
    {
        std::cerr << "Couldn't create audio stream: " << SDL_GetError() << std::endl;
        return 1;
    }

    if (!SDL_BindAudioStream(_audioDevice, _stream))
    {
        std::cerr << "Failed to bind stream to device: " << SDL_GetError() << std::endl;
        return 1;
    }

    if (!std::filesystem::exists(BANK_DIR) || !std::filesystem::is_directory(BANK_DIR))
    {
        return false;
    }

    const auto dirIterator = std::filesystem::directory_iterator(BANK_DIR);
    size_t amount = std::distance(dirIterator, std::filesystem::directory_iterator{});
    if (amount == 0)
    {
        return 1;
    }

    // load "audio bank"    
    _sounds.resize(MAX_AUDIO_OBJECTS, AudioObject{});

    Uint8* wavData{nullptr};
    Uint32 wavLen{0};
    for (auto& pair : BANK_LOAD_DATA)
    {
        if (!SDL_LoadWAV(pair.first, &_spec, &wavData, &wavLen))
        {
            std::cerr << "Couldn't load .wav file: " << SDL_GetError() << std::endl;
            continue;
        }
        _soundBank.data[pair.second].audio = wavData;
        _soundBank.data[pair.second].length = wavLen;
    }
    return 0;
}

void AudioEngine::Close() const
{
    SDL_DestroyAudioStream(_stream);
    SDL_CloseAudioDevice(_audioDevice);
}
