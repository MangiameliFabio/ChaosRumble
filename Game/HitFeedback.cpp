#include "HitFeedback.h"
#include "GameObject.h"

using namespace ChaosEngine;

HitFeedback::HitFeedback(GameObject* gameObject) : Component(gameObject) {
	initalScale = gameObject->getScale();
}

HitFeedback::~HitFeedback()
{
}

void HitFeedback::update(float deltaTime)
{
	if (currentLifeTime >= lifeTime) {
		getGameObject()->free();
	}

	glm::vec2 newScale = initalScale * (glm::abs(lifeTime - currentLifeTime) / (lifeTime / 100) / 100);

	getGameObject()->setScale(newScale);

	currentLifeTime += deltaTime;
}
