#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <string>
#include <format>
#include <array>
#include <iostream>
using namespace std;

class SoundManager
{
    public: 
        SoundManager();
        ~SoundManager() = default;

        bool loadSound(const std::string& key, const std::string& filename);
        void playSound(const std::string& key, bool isLoop, float volume = 100.0f, float pitch = 1.0f, sf::Vector2f position = sf::Vector2f{0.0f, 0.0f});
        bool loadMusic(const std::string& filename);
        void playMusic(bool loop = true);
        void stopMusic();
        void pauseMusic();
        void resumeMusic();

        void setMusicVolume(float volume);
        void setSoundVolume(float volume);
        float getMusicVolume() const;
        float getSoundVolume() const;
        bool isMusicPlaying() const;

    private:
        std::unordered_map<std::string, sf::SoundBuffer> sound_buffers;
        static const int SOUND_POOL_SIZE = 16;
        sf::SoundBuffer empty_buffer;
        std::vector<sf::Sound> sound_pool;
        int pool_index = 0;
        sf::Music music;
        float global_music_volume = 100.0f;
        float global_sound_volume = 100.0f;



};