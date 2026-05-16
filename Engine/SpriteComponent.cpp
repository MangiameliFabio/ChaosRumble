#include "SpriteComponent.h"
#include "GameObject.h"
#include <ChaosEngine.h>
#include "sre/SpriteAtlas.hpp"
#include <unordered_map>
#include "AnimationComponent.h"

namespace ChaosEngine {
	std::vector<SpriteComponent*> SpriteComponent::spriteComponentList;

	SpriteComponent::SpriteComponent(GameObject* gameObject) : Component(gameObject) {
		spriteComponentList.push_back(this);
	}

	SpriteComponent::~SpriteComponent()
	{
		auto it = std::find(spriteComponentList.begin(), spriteComponentList.end(), this);

		if (it != spriteComponentList.end()) {
			spriteComponentList.erase(it);
		}
	}

	void SpriteComponent::initialize(picojson::value& serializedData) {

		Component::initialize(serializedData);

		spriteName = serializedData.get("name").get<std::string>();
		// std::cout << spriteName << std::endl;
		spritePath = serializedData.get("sprite").get<std::string>();
		// LOG_INFO("spritePath: %s", spritePath);
		// std::cout << spritePath << std::endl;
				
		auto visible = serializedData.get("visible").get<bool>();
		SetupSprite();
		SetSpriteVisibility(visible);
	}

	void SpriteComponent::renderSprite(sre::SpriteBatch::SpriteBatchBuilder& spriteBatchBuilder) {
			Sprite.setPosition(gameObject->getPosition());
			Sprite.setRotation(gameObject->getRotation());
			Sprite.setScale(gameObject->getScale());
			if (spriteName == "background") {
				Sprite.setOrderInBatch(0);
			}
			else {
				Sprite.setOrderInBatch(1);
			}
			spriteBatchBuilder.addSprite(Sprite);
	}

	void SpriteComponent::SetupSprite()
	{
		if (spriteName == "background") {
			Sprite = CHAOSENGINE->GetBackGround();
		}
		else if (spriteName == "effect") {
			Sprite = CHAOSENGINE->GetEffectSpriteAtlas()->get(spritePath);
		}
		else if (!gameObject->getComponent<AnimationComponent>() && spriteName != "background") {
			Sprite = CHAOSENGINE->GetSpriteAtlas()->get(spritePath);
		}
	}

	// Could be useful to hide the slab animation/sprite when not in use
	void SpriteComponent::SetSpriteVisibility(bool visible) {
		
		// getting the color values from sprite could be: 
		// [255, 255, 255, 1] a.k.a [Red = x, Green = y, Blue = z, Alpha = w]
		glm::vec4 color = Sprite.getColor();

		if (visible) {
			color.w = 1.f;
			Sprite.setColor(color);
		}
		else {
			color.w = 0.f;
			Sprite.setColor(color);
		}
	}
}

