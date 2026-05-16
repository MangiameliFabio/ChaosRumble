#include "PhysicsTest.h"
#include "ChaosEngine.h"

#include <Physics/PhysicsEngine.h>
#include <Physics/PhysicsComponent.h>
#include <Physics/CollisionMesh/CollisionMesh.h>

using namespace ChaosEngine;

PhysicsTest::PhysicsTest(GameObject* gameObject) : Component(gameObject) {

}

PhysicsTest::~PhysicsTest()
{
}

void PhysicsTest::start()
{
	shapeA = Engine::GetInstance()->CreateGameObject(std::string("Shape"));
	shapeA->setPosition({ 100, 300 });

	auto phys_comp = shapeA->addComponent<PhysicsComponent>();
	phys_comp->setVelocity({ 30,-100 });


	auto coll_shape = phys_comp->createCollisionMesh<CircleCollisionMesh>();
	coll_shape->setRadius(10.f);


	shapeB = Engine::GetInstance()->CreateGameObject(std::string("Shape2"));
	shapeB->setPosition({ 400.f, 25.f});
	shapeB->setRotation(-20.f);

	auto phys_comp2 = shapeB->addComponent<PhysicsComponent>();
	phys_comp2->setVelocity({ 0, 0});
	phys_comp2->movable = false;

	auto coll_shape2 = phys_comp2->createCollisionMesh<RectangleCollisionMesh>();
	coll_shape2->setSize({ 800.f, 50.f });
}

void PhysicsTest::update(float deltaTime)
{
	/*static float counter = 0;

	if (counter >= 0.2) {
		counter = 0.f;

		auto engine = Engine::GetInstance();

		glm::vec2 randPos = { engine->randFloatRange(0, engine->WIN_SIZE.x), engine->randFloatRange(0, engine->WIN_SIZE.y) };
		float randRadius = engine->randFloatRange(10.f, 30.f);
		float randAngle = engine->randFloatRange(0.f, 360.f);

		auto results = PhysicsEngine::GetInstance()->getObjectsInCircle(randPos, randRadius);

		if (results.size() > 0) {
			return;
		}

		auto obj = engine->CreateGameObject(std::string("Shape"));
		obj->setPosition(randPos);
		obj->setRotation(randAngle);

		auto phys_comp = obj->addComponent<PhysicsComponent>();
		phys_comp->setVelocity({ engine->randFloatRange(-100.f, 100.f), engine->randFloatRange(-100.f, 100.f) });
		phys_comp->setMass(engine->randFloatRange(10.f, 1000.f));

		auto coll_shape = phys_comp->createCollisionMesh<CircleCollisionMesh>();
		coll_shape->setRadius(randRadius);
	}
	else {
		counter += deltaTime;
	}*/

	auto physComp = shapeA->getComponent<PhysicsComponent>();
	physComp->setVelocity(physComp->getVelocity() += glm::vec2(0.f, -1.f) * GRAVITY_FORCE);
}