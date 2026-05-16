#pragma once

#include "Component.h"
#include "CollisionMesh/CollisionMesh.h"
#include "glm/glm.hpp"

#include <picojson.h>
#include <bitset>

const size_t BITSET_SIZE = 8;

namespace ChaosEngine {
	struct CollisionLayer {
		CollisionLayer() { _collisionLayerMask = std::bitset<BITSET_SIZE>("10000000"); }
		~CollisionLayer() {}

		void setCollisionLayerMask(const std::string& collisionLayerMask) {
			if (collisionLayerMask.size() != BITSET_SIZE) {
				throw std::invalid_argument("Collision layer mask must match the bitset size.");
			}
			_collisionLayerMask = std::bitset<BITSET_SIZE>(collisionLayerMask);
		}
		const std::bitset<BITSET_SIZE>& getCollisionLayerMask() const {
			return _collisionLayerMask;
		}

		static bool checkLayer(const CollisionLayer& layerA, const CollisionLayer& layerB) {
			return (layerA.getCollisionLayerMask() & layerB.getCollisionLayerMask()).any();
		}

	private:
		std::bitset<BITSET_SIZE> _collisionLayerMask;
	};

	class PhysicsComponent : public Component {
	public:
		PhysicsComponent(GameObject* gameObject);
		~PhysicsComponent();

		void initialize(picojson::value& serializedData) override;
		void updateVelocity(float deltaTime);

		void applyImpulse(const glm::vec2& force);
		void callOverlapCallback(GameObject* obj);
		void callCollisionCallback(GameObject* obj, glm::vec2 normal);

		void setMass(float mass) { _mass = mass; };
		float getMass() { return _mass; };

		void setVelocity(glm::vec2 velocity) { _velocity = velocity; };
		glm::vec2 getVelocity() { return _velocity; };

		void setAngularVelocity(float angularVelocity) { _angularVelocity = angularVelocity; };
		float getAngularVelocity() { return _angularVelocity; };

		CollisionMesh* getCollisionMesh() const { return _collisionMesh.get(); };

		template<class T>
		T* createCollisionMesh() {
			static_assert(std::is_base_of<CollisionMesh, T>::value, "T must derive from CollisionMesh");

			auto obj = std::make_shared<T>();

			_collisionMesh = std::static_pointer_cast<CollisionMesh>(obj);

			_collisionMesh->setPosition(gameObject->getPosition());
			_collisionMesh->setScale(gameObject->getScale());
			_collisionMesh->setRotation(gameObject->getRotation());

			return obj.get();
		}

		std::function<void (GameObject*)> onOverlap = nullptr;
		std::function<void(GameObject*, glm::vec2)> onCollision = nullptr;

		CollisionLayer collisionLayer;
		bool movable = true;
		bool isTrigger = false;

	private:
		std::shared_ptr<CollisionMesh> _collisionMesh;
		glm::vec2 _velocity = { 0.f, 0.f };
		float _angularVelocity = 0.f;

		float _mass = 100.0f;
	};
}


