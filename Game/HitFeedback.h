#pragma once
#include <Component.h>

using namespace ChaosEngine;

class HitFeedback : public Component {
public:
	enum Type {
		SLAP,
		MISS,
		KILL
	};

	HitFeedback(GameObject* gameObject);
	~HitFeedback();

	void update(float deltaTime) override;
private:
	float lifeTime = 0.5f;
	float currentLifeTime = 0.f;

	glm::vec2 initalScale = glm::vec2(0.f, 0.f);
};