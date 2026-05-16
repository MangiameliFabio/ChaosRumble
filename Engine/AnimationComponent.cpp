#include "AnimationComponent.h"

namespace ChaosEngine {
	std::vector<AnimationComponent*> AnimationComponent::animationComponentList;

	AnimationComponent::AnimationComponent(GameObject* gameObject) : SpriteComponent(gameObject) {
		animationComponentList.push_back(this);
	}

	AnimationComponent::~AnimationComponent()
	{
		auto it = std::find(animationComponentList.begin(), animationComponentList.end(), this);

		if (it != animationComponentList.end()) {
			animationComponentList.erase(it);
		}
	}

	void AnimationComponent::initialize(picojson::value& serializedData) {
		Component::initialize(serializedData);

		auto animPath = serializedData.get("spriteSheet").get<std::string>();
		// std::cout << animPath << std::endl;
		LoadAnimations(animPath);

		auto animName = serializedData.get("name").get<std::string>();
		auto animLoop = serializedData.get("loop").get<bool>();
		PlayAnimation(animName, animLoop, 0);
	}

	void AnimationComponent::LoadAnimations(const std::string& filepath) {
		// LOG_INFO("filepath: ", filepath);
		// it cannot load the file

		animations = LoadAnimationsFromJSON(filepath);
	}

	void AnimationComponent::renderSprite(sre::SpriteBatch::SpriteBatchBuilder& spriteBatchBuilder) {
		auto& frame = currentAnimation->frames[currentFrameIndex];
		SetSprite(CHAOSENGINE->GetSpriteAtlas()->get(frame.fileName));
		Sprite.setPosition(gameObject->getPosition());
		Sprite.setRotation(gameObject->getRotation());
		// LOG_INFO("this is the scale of gameObject: %f", gameObject->getScale());
		Sprite.setScale(gameObject->getScale());
		Sprite.setOrderInBatch(1);
		//std::cout << Sprite.getOrderInBatch() << std::endl;
		spriteBatchBuilder.addSprite(Sprite);
	}

	void AnimationComponent::PlayAnimation(const std::string& animationName, bool loop, int start) {
		if (animations.find(animationName) != animations.end() && start == 0) {
			currentAnimation = &animations[animationName];
			currentFrameIndex = 0;
			elapsedTime = 0.f;
			currentAnimation->loop = loop;
			currentAnimation->currAnim = animationName;
			isPlaying = true;
		}
		else if (animations.find(animationName) != animations.end() && animationName != currentAnimation->currAnim) {
			currentAnimation = &animations[animationName];
			currentFrameIndex = 0;
			elapsedTime = 0.f;
			currentAnimation->loop = loop;
			currentAnimation->currAnim = animationName;
			isPlaying = true;
		}
	}

	void AnimationComponent::Update(float deltaTime) {
		if (!isPlaying || !currentAnimation) return;

		elapsedTime += deltaTime * 1000;
		while (elapsedTime >= currentAnimation->frames[currentFrameIndex].duration) {
			elapsedTime -= currentAnimation->frames[currentFrameIndex].duration;
			currentFrameIndex++;

			if (currentFrameIndex >= currentAnimation->frames.size()) {
				if (currentAnimation->loop) {
					currentFrameIndex = 0;
				}
				else {
					currentFrameIndex = currentAnimation->frames.size() - 1;
					isPlaying = false;
					break;
				}
			}
		}

		auto& frame = currentAnimation->frames[currentFrameIndex];

		// std::cout << frame.fileName << std::endl;
	}
}