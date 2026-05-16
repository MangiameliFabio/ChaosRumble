#include "PhysicsComponent.h"
#include <Debug/DebugCircle.h>
#include <Debug/DebugRectangle.h>
#include "PhysicsEngine.h"

namespace ChaosEngine {
	PhysicsComponent::PhysicsComponent(GameObject* gameObject) : Component(gameObject) {
		ChaosEngine::PhysicsEngine::GetInstance()->addPhysicsObject(this);
	};

	PhysicsComponent::~PhysicsComponent() {
		ChaosEngine::PhysicsEngine::GetInstance()->removePhysicsObject(this);
	}

	void PhysicsComponent::initialize(picojson::value& serializedData)
	{
		Component::initialize(serializedData);

		_mass = serializedData.get("mass").get<double>();
		auto shape = serializedData.get("shape").get<std::string>();

		if (shape == "circle") {
			createCollisionMesh<CircleCollisionMesh>();
			auto radius = serializedData.get("radius").get<double>();

			static_cast<CircleCollisionMesh*>(_collisionMesh.get())->setRadius(radius);
		}
		else if (shape == "rectangle") {
			createCollisionMesh<RectangleCollisionMesh>();

			auto size = serializedData.get("size").get<picojson::array>();

			static_cast<RectangleCollisionMesh*>(_collisionMesh.get())->setSize({ size[0].get<double>(),size[1].get<double>() });
		}

		if (serializedData.contains("collisionMask")) {
			auto collisionMask = serializedData.get("collisionMask").get<std::string>();
			collisionLayer.setCollisionLayerMask(collisionMask);
		}

		if (serializedData.contains("movable")) {
			movable = serializedData.get("movable").get<bool>();
		}
		
	}

	void PhysicsComponent::updateVelocity(float deltaTime)
	{
		if (movable) {
			_velocity += -_velocity * FRICTION;

			gameObject->setPosition(gameObject->getPosition() + _velocity * deltaTime);
			gameObject->setRotation(gameObject->getRotation() + _angularVelocity * deltaTime);

			_collisionMesh->setPosition(gameObject->getPosition());
			_collisionMesh->setScale(gameObject->getScale());
			_collisionMesh->setRotation(gameObject->getRotation());
		}
	}

	void PhysicsComponent::applyImpulse(const glm::vec2& force)
	{
		if (!movable) return;

		_velocity += force;
	}
	void PhysicsComponent::callOverlapCallback(GameObject* obj)
	{
		if (!onOverlap) return;

		onOverlap(obj);
	}
	void PhysicsComponent::callCollisionCallback(GameObject* obj, glm::vec2 normal)
	{
		if (!onCollision) return;

		onCollision(obj, normal);
	}
}

