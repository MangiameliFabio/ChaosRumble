#pragma once

#include "Component.h"
#include "CollisionMesh.h"

namespace ChaosEngine {
	class CircleCollisionMesh : public CollisionMesh {
	public:
		CircleCollisionMesh();
		~CircleCollisionMesh();

		float getRadius() { return _radius; };
		void setRadius(float newRadius);

		glm::vec2 findFurthestPoint(const glm::vec2& direction) const override;

	private:
		float _radius = 1.f;
	};
}