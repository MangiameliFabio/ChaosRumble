#pragma once
#include "DebugShape.h"
#include "sre/SpriteBatch.hpp"

class GameObject;

namespace ChaosEngine {
	class DebugRectangle : public DebugShape {
	public:
		DebugRectangle();
		void RenderDebugShape(sre::SpriteBatch::SpriteBatchBuilder& spriteBatchBuilder) override;
		void SetRotation(float rotation);
		glm::vec2 size = {1.f, 1.f};
	};


}