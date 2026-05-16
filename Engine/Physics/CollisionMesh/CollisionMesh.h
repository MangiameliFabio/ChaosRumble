#pragma once

#include "Debug/DebugShape.h"

namespace ChaosEngine {
	class CollisionMesh {
	public:
		CollisionMesh();
		~CollisionMesh();

		virtual glm::vec2 findFurthestPoint(const glm::vec2& direction) const = 0;

		glm::vec2 getPosition() const { return _pos;  };
		glm::vec2 getScale() const { return _scale; };
		float getRotation() const { return _rotation; };

		void setPosition(glm::vec2 newPos);
		void setScale(glm::vec2 newScale);
		void setRotation(float newRotation);

		void showCollisionMesh(bool show);

		DebugShape* getShape() { return debugShape.get(); };

	protected:
		std::shared_ptr<DebugShape> debugShape;
		glm::vec4 debugShapeColor = { 0.176f,0.851f,0.957f, 0.8f };

	private:
		glm::vec2 _pos = {0,0};
		glm::vec2 _scale = { 0,0 };
		float _rotation = 0.f;
	};
}

#include "CircleCollisionMesh.h"
#include "RectangleCollisionMesh.h"