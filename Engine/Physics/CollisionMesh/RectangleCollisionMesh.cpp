#include "RectangleCollisionMesh.h"
#include "Debug/DebugCircle.h"
#include "Debug/DebugRectangle.h"

#include "ChaosEngine.h"

namespace ChaosEngine {
	RectangleCollisionMesh::RectangleCollisionMesh()
	{
		debugShape = std::make_shared<DebugRectangle>();

		debugShape->setPosition(getPosition());
		debugShape->setScale(getScale());
		debugShape->setRotation(getRotation());
		debugShape->setColor(debugShapeColor);
		debugShape->setHidden(true);
	}

	RectangleCollisionMesh::~RectangleCollisionMesh()
	{
	}

	glm::vec2 RectangleCollisionMesh::findFurthestPoint(const glm::vec2& direction) const
	{
		auto rotatedDirection = ChaosEngine::Engine::GetInstance()->RotatePointDegrees(direction, -getRotation());

		glm::vec2 maxPoint = {0.f , 0.f};
		float maxDistance = -FLT_MAX;

		for (glm::vec2 vertex : _vertices) {
			float distance = dot(vertex, rotatedDirection);
			if (distance > maxDistance) {
				maxDistance = distance;
				maxPoint = vertex;
			}
		}

		maxPoint = ChaosEngine::Engine::GetInstance()->RotatePointDegrees(maxPoint, getRotation());

		return getPosition() + maxPoint;
	}

	void RectangleCollisionMesh::setSize(const glm::vec2&& newSize)
	{
		_size = newSize;

		_vertices.resize(4);

		_vertices[0] = { -_size.x / 2, _size.y / 2 };
		_vertices[1] = { _size.x / 2, _size.y / 2 };
		_vertices[2] = { _size.x / 2, -_size.y / 2 };
		_vertices[3] = { -_size.x / 2, -_size.y / 2 };

		static_cast<DebugRectangle*>(debugShape.get())->size = getSize();
	}
}
