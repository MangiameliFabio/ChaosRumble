#pragma once

#include "SpriteComponent.h"
#include <unordered_map>

namespace ChaosEngine {
	class AnimationComponent : public SpriteComponent {
	private:
		std::unordered_map<std::string, Animation> animations;
		Animation* currentAnimation = nullptr;

		size_t currentFrameIndex = 0;
		float elapsedTime = 0.0f;
		bool isPlaying = false;

	public:
		AnimationComponent(GameObject* gameObject);
		~AnimationComponent();

		void initialize(picojson::value& serializedData) override;

		void LoadAnimations(const std::string& filepath);
		void PlayAnimation(const std::string& animationName, bool loop = true, int start = 0);
		void Update(float deltaTime);

		static std::vector<AnimationComponent*> AnimationComponent::animationComponentList;

		void renderSprite(sre::SpriteBatch::SpriteBatchBuilder& spriteBatchBuilder) override;
	};
}