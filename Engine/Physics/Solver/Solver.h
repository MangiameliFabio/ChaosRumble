#pragma once

#include "glm/glm.hpp"

namespace ChaosEngine {
	class PhysicsComponent;

	class Solver {
	public:
		Solver(PhysicsComponent* objA, PhysicsComponent* objB, glm::vec2 normal, float depth) {
			_objA = objA;
			_objB = objB;

			_depth = depth;
			_normal = normal;
		};
		~Solver() {};

		virtual void solve(float deltaTime) {}
	protected:
		PhysicsComponent* _objA;
		PhysicsComponent* _objB;

		glm::vec2 _normal;
		float _depth;
	};
}