#pragma once
#include <SFML/Audio.hpp>
#include <unordered_map>
#include <string>

class SoundManager {
private:
    std::unordered_map<std::string, sf::SoundBuffer> buffers;
    std::unordered_map<std::string, sf::Sound> sounds;

public:
    bool loadSound(const std::string& name, const std::string& filename) {
        sf::SoundBuffer buffer;
        if (!buffer.loadFromFile(filename)) {
            return false;
        }
        buffers[name] = buffer;
        sounds[name].setBuffer(buffers[name]);
        return true;
    }

    void playSound(const std::string& name) {
        if (sounds.find(name) != sounds.end()) {
            sounds[name].play();
        }
    }
};
