#pragma once

#include "Component.h"
#include "SDL_mixer.h"
#include "picojson.h"

namespace ChaosEngine {
	class GameObject;

	class AudioPlayerComponent : public Component {
	public:
		AudioPlayerComponent(GameObject* gameObject);
		~AudioPlayerComponent();

		void initialize(picojson::value& serializedData) override;

		void playSound(int loop = 0);
		void stopSound();
		void pauseSound();
		void setVolume(int volume);

		bool loadSound(const std::string& filePath);
	
	private:
		Mix_Chunk* sound = nullptr;
	};
}