#include "DebugCircle.h"

#include "GameObject.h"
#include "ChaosEngine.h"

namespace ChaosEngine {
	DebugCircle::DebugCircle() : DebugShape()
	{
		setSprite(Engine::GetInstance()->GetDebugSpriteAtlas()->get("Circle.png"));
	}

	void DebugCircle::RenderDebugShape(sre::SpriteBatch::SpriteBatchBuilder& spriteBatchBuilder)
	{
		_debugSprite.setScale(glm::vec2(radius * 2 * 0.01f, radius * 2 * 0.01)); //Needs to be scaled down because the base sprite is 100x100

		DebugShape::RenderDebugShape(spriteBatchBuilder);
	}
}
