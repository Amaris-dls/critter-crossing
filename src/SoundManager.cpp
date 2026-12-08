#include "SoundManager.h"

SoundManager::SoundManager() {
    sound_pool.reserve(SOUND_POOL_SIZE);
    for(int i = 0; i < SOUND_POOL_SIZE; i++) {
        sound_pool.emplace_back(empty_buffer);
    }
}

bool SoundManager::loadSound(const std::string& key, const std::string& filename) {
    sf::SoundBuffer buffer;
    if (!buffer.loadFromFile(filename)) {
        std::cout << "Failed to load sound: " << filename << std::endl;
        return false;
    }
    sound_buffers[key] = std::move(buffer);
    return true;
}

void SoundManager::playSound(const std::string& key, bool isLoop, float volume, float pitch, sf::Vector2f position) {
    auto iterator    = sound_buffers.find(key);
    if (iterator == sound_buffers.end()) {
        std::cout << "sound key not found" << std::endl;
        return;
    }
    int attempts = 0;
    while(sound_pool[pool_index].getStatus() == sf::Sound::Status::Playing && attempts < SOUND_POOL_SIZE) {
        pool_index = (pool_index + 1) % SOUND_POOL_SIZE;
        attempts++;
    }
    sf::Sound& sound = sound_pool[pool_index];
    sound.setBuffer(iterator->second); 
    sound.setLooping(isLoop);
    sound.setVolume(volume);
    sound.setPitch(pitch);
    sound.setPosition({position.x, 0.0f, position.y});
    sound.play();
    pool_index = (pool_index + 1) % SOUND_POOL_SIZE;
     
}   

bool SoundManager::loadMusic(const std::string& filename) {
    if (!music.openFromFile(filename)) {
        std::cout << "Failed to load music: " << filename << std::endl;
        return false;
    }
    music.setVolume(global_music_volume);
    return true;
}
void SoundManager::playMusic(bool loop) {
    music.setLooping(loop);
    music.play();
}
void SoundManager::stopMusic() {
    music.stop();
}
void SoundManager::pauseMusic() {
    music.pause();
}
void SoundManager::resumeMusic() {
    if(music.getStatus() == sf::Music::Status::Paused) {
        music.play();
    }
}
void SoundManager::setMusicVolume(float volume) {
    global_music_volume = std::clamp(volume, 0.0f, 100.0f);
    music.setVolume(global_music_volume);
}
void SoundManager::setSoundVolume(float volume) {
    global_sound_volume = std::clamp(volume, 0.0f, 100.0f);
}
float SoundManager::getMusicVolume() const {
    return global_music_volume;
}
float SoundManager::getSoundVolume() const {
    return global_sound_volume;
}
bool SoundManager::isMusicPlaying() const {
    return music.getStatus() == sf::Music::Status::Playing;
}