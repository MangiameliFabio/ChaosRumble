#pragma once
#include "DebugShape.h"
#include "sre/SpriteBatch.hpp"

class GameObject;

namespace ChaosEngine {
	class DebugCircle : public DebugShape {
	public:
		DebugCircle();
		void RenderDebugShape(sre::SpriteBatch::SpriteBatchBuilder& spriteBatchBuilder) override;

		float radius = 1.f;
	};
}