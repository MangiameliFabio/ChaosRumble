#pragma once

#include "ChaosEngine.h"
#include "Component.h"

using namespace ChaosEngine;

class PhysicsTest : public Component {
public:
	PhysicsTest(GameObject* gameObject);
	~PhysicsTest();

	void start() override;
	void update(float deltaTime) override;

	GameObject* shapeA;
	GameObject* shapeB;
	GameObject* shapeC;
	GameObject* shapeD;
};