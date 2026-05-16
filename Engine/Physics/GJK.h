#pragma once

#include "glm/glm.hpp"
#include <vector>

namespace ChaosEngine {
	class CollisionMesh;

	class GJK {
	public:
		GJK() {}
		~GJK() {}
		bool collisionDetection(const CollisionMesh& colliderA, const CollisionMesh& colliderB);

		std::vector<glm::vec2> getSimplex() { return _currentSimplex; };

	private:
		bool handleSimplex(std::vector<glm::vec2>& simplex, glm::vec2& direction);

		glm::vec2 support(const CollisionMesh& colliderA, const CollisionMesh& colliderB, glm::vec2& direction);
		glm::vec2 getOutwardPerpendicular(const glm::vec2& A, const glm::vec2& B, const glm::vec2& C);

		std::vector<glm::vec2> _currentSimplex;
	};
}
