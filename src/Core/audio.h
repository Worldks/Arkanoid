#ifndef AUDIO_H_SENTRY
#define AUDIO_H_SENTRY


#include "../miniaudio.h"


#include <queue>
#include <array>


// Need uninitialize miniaudio in the end of app

// "Singletone" class of Audio system 
// Use "Event" Queue pattern (ball's can move fast)


enum class SoundId {
    BallHit,
    CarriageHit,
    ExtraLife,
    CarriageWidth,
    HitUnbreakableBrick,
    DestroyBrick
    // ...
};


struct requestSound
{
    SoundId id;
};


class Audio
{
public:
    Audio() = default;
    ~Audio();
    Audio(const Audio&) = delete;
    Audio& operator=(const Audio&) = delete;
    Audio(Audio&&) = delete;
    Audio& operator=(Audio&&) = delete;

    static int init();
    static void update();  // process sounds per frame
    static void enqueueSound(SoundId id);

    static void playMusic(const char *soundfFileName);

    static bool isFileMusicExist(const char* fileName);
private:
    static void playSoundForId(SoundId id, float volume);
    static ma_sound* getSoundById(SoundId id);

    static ma_engine m_audio_engine;
    static bool m_musicInitialized;
    
    // Queue for storing requests for plaing sounds 
    static std::queue<requestSound> m_queue;        // Should use ciclic buffer?
    static std::array<ma_sound, 6> m_sounds;
    static ma_sound m_backgroundMusic;
};

#endif