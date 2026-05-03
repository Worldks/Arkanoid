#define MINIAUDIO_IMPLEMENTATION
#include "../miniaudio.h"
#include "audio.h"


#include <stdio.h>
#include <unordered_map>
#include <algorithm>
#include <cmath>
#include <array>


ma_engine Audio::m_audio_engine;
std::queue<requestSound> Audio::m_queue;
std::array<ma_sound, 6> Audio::m_sounds;
ma_sound Audio::m_backgroundMusic;
bool Audio::m_musicInitialized = false;


Audio::~Audio()
{
    ma_sound_stop(&m_backgroundMusic);
    ma_sound_uninit(&m_backgroundMusic);

    for (auto& sound : m_sounds) {
        ma_sound_stop(&sound);
        ma_sound_uninit(&sound);
    }

    ma_engine_uninit(&m_audio_engine);
    printf("Audio::~Audio()\n");
}


int Audio::init()
{
    ma_result result;
    result = ma_engine_init(NULL, &m_audio_engine);
    if(result != MA_SUCCESS)
    {
        printf("Failed to initialize audio engine.\n");
        return 1;
    }

    // Инициализация звуков по SoundId
    // Примеры путей — подставьте свои
    auto initSound = [&](SoundId id, const char* path)
    {
        ma_sound* s = nullptr;
        switch (id) {
            case SoundId::BallHit:                  s = &m_sounds[0]; break;
            case SoundId::CarriageHit:              s = &m_sounds[1]; break;
            case SoundId::ExtraLife:                s = &m_sounds[2]; break;
            case SoundId::CarriageWidth:            s = &m_sounds[3]; break;
            case SoundId::HitUnbreakableBrick:      s = &m_sounds[4]; break;
            case SoundId::DestroyBrick:             s = &m_sounds[5]; break;
        }
        if (s) {
            ma_result r = ma_sound_init_from_file(&m_audio_engine, path,
                                                  0, nullptr, nullptr, s);
            if (r != MA_SUCCESS) {
                printf("Failed to load sound: %s\n", path);
            } else {
                ma_sound_set_spatialization_enabled(s, MA_FALSE);
            }
        }
    };

    initSound(SoundId::BallHit,                 "../resources/sounds/ball.mp3");
    initSound(SoundId::CarriageHit,             "../resources/sounds/laser.mp3");
    initSound(SoundId::ExtraLife,               "../resources/sounds/extraLife2.mp3");
    initSound(SoundId::CarriageWidth,           "../resources/sounds/carriageWidth.mp3");
    initSound(SoundId::HitUnbreakableBrick,     "../resources/sounds/hitUnbreakableBrick.mp3");
    initSound(SoundId::DestroyBrick,            "../resources/sounds/destroyBrick.mp3");

    return 0;
}


void Audio::update()
{
    std::unordered_map<SoundId, int> counters;

    while (!m_queue.empty()) {
        auto req = m_queue.front();
        m_queue.pop();
        counters[req.id]++;  // считаем количество запросов
    }

    for (auto& [id, count] : counters) {
        // ограничиваем максимум, чтобы не спамить
        int playCount = (std::min)(count, 3);               //  Почему не хотел компилировать под Винду std::min, пока я его не обернул в скобки?
 
        // уменьшаем громкость, если много попаданий в этом кадре
        float baseVolume = 1.0f;
        float volume = baseVolume / std::sqrt((float)count); // чем больше count, тем тише
 
        for (int i = 0; i < playCount; ++i) {
            // здесь уже можно вызвать ma_engine_play_sound или ma_sound_start(...)
            // с заданной громкостью
            playSoundForId(id, volume);
        }
    }
}


ma_sound* Audio::getSoundById(SoundId id)
{
    switch (id) {
        case SoundId::BallHit:                  return &Audio::m_sounds[0];
        case SoundId::CarriageHit:              return &Audio::m_sounds[1];
        case SoundId::ExtraLife:                return &Audio::m_sounds[2];
        case SoundId::CarriageWidth:            return &Audio::m_sounds[3];
        case SoundId::HitUnbreakableBrick:      return &Audio::m_sounds[4];
        case SoundId::DestroyBrick:             return &Audio::m_sounds[5];
    }
    return nullptr;
}


void Audio::playSoundForId(SoundId id, float volume)
{
    ma_sound* sound = getSoundById(id);
    if (!sound) return;

    ma_sound_set_volume(sound, volume);
    ma_sound_seek_to_pcm_frame(sound, 0);    // начать сначала
    ma_sound_start(sound);
}


void Audio::enqueueSound(SoundId id)
{
    m_queue.push(requestSound{id});
}


void Audio::playMusic(const char *soundfFileName)     //  playback looped background sound
{
    // Если музыка уже инициализирована — освобождаем её
    if (m_musicInitialized)
    {
        ma_sound_stop(&m_backgroundMusic);
        ma_sound_uninit(&m_backgroundMusic);
        m_musicInitialized = false;
    }
    ma_result result = ma_sound_init_from_file(&m_audio_engine, soundfFileName, 
        MA_SOUND_FLAG_STREAM, NULL, NULL, &m_backgroundMusic);
    if(result != MA_SUCCESS)
    {
        printf("Failed to init background music.\n");
        return;
    }
    m_musicInitialized = true;
    ma_sound_set_looping(&m_backgroundMusic, MA_TRUE);
    ma_sound_start(&m_backgroundMusic);
}


bool Audio::isFileMusicExist(const char* fileName)      //  Fix
{
    ma_result result;
    ma_decoder m_audio_decoder_test;

    result = ma_decoder_init_file(fileName, NULL, &m_audio_decoder_test);
    ma_decoder_uninit(&m_audio_decoder_test);
    if(result != MA_SUCCESS)
        return false;
    return true;
}