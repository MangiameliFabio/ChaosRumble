#pragma once

#include "Solver.h"
#include "glm/glm.hpp"

namespace ChaosEngine {
	class PhysicsComponent;

	class ImpulseSolver : public Solver {
	public:
		ImpulseSolver(PhysicsComponent* objA, PhysicsComponent* objB, glm::vec2 normal, float depth);
		~ImpulseSolver() {}

		void solve(float deltaTime) override;
	};
}