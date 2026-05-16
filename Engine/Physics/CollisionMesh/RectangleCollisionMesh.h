#pragma once

#include "Component.h"
#include "CollisionMesh.h"

namespace ChaosEngine {
	class DebugCircle;
	class RectangleCollisionMesh : public CollisionMesh {
	public:
		RectangleCollisionMesh();
		~RectangleCollisionMesh();

		glm::vec2 findFurthestPoint(const glm::vec2& direction) const override;

		glm::vec2& getSize() { return _size; }
		void setSize(const glm::vec2&& newSize);

	private:
		std::vector<glm::vec2> _vertices;

		glm::vec2 _size = {1.f, 1.f};
	};
}