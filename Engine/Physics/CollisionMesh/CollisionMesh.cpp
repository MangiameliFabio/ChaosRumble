#include "CollisionMesh.h"

namespace ChaosEngine {
	CollisionMesh::CollisionMesh()
	{
	}

	CollisionMesh::~CollisionMesh()
	{
	}

	void CollisionMesh::setPosition(glm::vec2 newPos)
	{
		_pos = newPos;

		debugShape->setPosition(_pos);
	}

	void CollisionMesh::setScale(glm::vec2 newScale)
	{
		_scale = newScale;

		debugShape->setScale(newScale);
	}

	void CollisionMesh::setRotation(float newRotation)
	{
		_rotation = newRotation;

		debugShape->setRotation(newRotation);
	}

	void CollisionMesh::showCollisionMesh(bool show)
	{
		debugShape->setHidden(show);
	}

}
