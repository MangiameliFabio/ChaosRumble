#pragma once

#include "glm/glm.hpp"

#include <memory>
#include <vector>

#define RESTITUTION_COEFFICIENT 1.f
#define FRICTION 0.01f
#define GRAVITY_FORCE 9.81f

namespace ChaosEngine {
	class PhysicsComponent;
	class CollisionMesh;
	class CircleCollisionMesh;
	class GameObject;
	class Solver;
	class GJK;
	class EPA;

	class PhysicsEngine {
	private:
		static PhysicsEngine* _instance;

	public:
		PhysicsEngine();
		~PhysicsEngine();

		static PhysicsEngine* GetInstance() { return _instance; }

		void addPhysicsObject(PhysicsComponent* obj);
		void removePhysicsObject(PhysicsComponent* obj);
		void step(float deltaTime);

		std::vector<GameObject*> getObjectsInCircle(glm::vec2& center, float radius);

	private:
		bool collisionDetection(PhysicsComponent* objA, PhysicsComponent* objB, glm::vec2& penetrationNormal, float& penetrationDepth);

		bool circularCollisionDetection(CircleCollisionMesh* shapeA, CircleCollisionMesh* shapeB, glm::vec2& penetrationNormal, float& penetrationDepth);
		bool checkCollisionLayers(PhysicsComponent* objA, PhysicsComponent* objB);

		std::vector<PhysicsComponent*> _physObjContainer;
		std::vector<std::shared_ptr<Solver>> _solver;

		std::shared_ptr<GJK> _gjk;
		std::shared_ptr<EPA> _epa;
	};
}