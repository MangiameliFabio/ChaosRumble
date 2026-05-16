#include "CircleCollisionMesh.h"
#include "Debug/DebugCircle.h"

namespace ChaosEngine {
	CircleCollisionMesh::CircleCollisionMesh()
	{
		debugShape = std::make_shared<DebugCircle>();

		debugShape->setPosition(getPosition());
		debugShape->setScale(getScale());
		debugShape->setRotation(getRotation());
		debugShape->setColor(debugShapeColor);
		debugShape->setHidden(true);
	}

	CircleCollisionMesh::~CircleCollisionMesh()
	{
	}

	void CircleCollisionMesh::setRadius(float newRadius)
	{
		_radius = newRadius;

		static_cast<DebugCircle*>(debugShape.get())->radius = _radius;
	}

	glm::vec2 CircleCollisionMesh::findFurthestPoint(const glm::vec2& direction) const
	{
		return getPosition() + glm::normalize(direction) * _radius;
	}
}
