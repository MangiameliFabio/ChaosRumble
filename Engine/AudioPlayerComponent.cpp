#include "AudioPlayerComponent.h"

#include "GameObject.h"

#include <iostream>

namespace ChaosEngine {
	AudioPlayerComponent::AudioPlayerComponent(GameObject* gameObject) : Component(gameObject) {

	}

	AudioPlayerComponent::~AudioPlayerComponent()
	{
		if (sound) {
			Mix_FreeChunk(sound);
		}
	}

	void AudioPlayerComponent::initialize(picojson::value& serializedData)
	{
		Component::initialize(serializedData);

		auto filePath = serializedData.get("filePath").get<std::string>();
		auto loops = serializedData.get("loops").get<double>();
		auto volume = serializedData.get("volume").get<double>();
		auto startInstant = serializedData.get("startInstant").get<bool>();

		loadSound(filePath);

		if (startInstant) {
			playSound(loops);
		}

		setVolume(volume);
	}

	bool AudioPlayerComponent::loadSound(const std::string& filePath)
	{
		if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) < 0) {
			std::cerr << "Failed to initialize SDL_mixer: " << Mix_GetError() << std::endl;
			return -1;
		}

		sound = Mix_LoadWAV(filePath.c_str());
		if (sound == nullptr) {
			std::cerr << "Audio failed to load: " << Mix_GetError() << std::endl;
			return false;
		}
		return true;
	}
	void AudioPlayerComponent::playSound(int loop)
	{
		Mix_PlayChannel(-1, sound, loop);
	}
	void AudioPlayerComponent::stopSound()
	{
		Mix_HaltChannel(-1);
	}
	void AudioPlayerComponent::pauseSound()
	{
		if (Mix_Playing(-1)) {
			Mix_Pause(-1);
		}
	}
	void AudioPlayerComponent::setVolume(int volume)
	{
		if (volume >= 0 && volume <= 128) {
			Mix_VolumeChunk(sound, volume);
		}
	}
}

