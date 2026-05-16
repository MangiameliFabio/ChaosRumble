#include "DebugRectangle.h"

#include "GameObject.h"
#include "ChaosEngine.h"

namespace ChaosEngine {
	DebugRectangle::DebugRectangle() : DebugShape()
	{
		setSprite(Engine::GetInstance()->GetDebugSpriteAtlas()->get("Rectangle.png"));
	}
	void DebugRectangle::RenderDebugShape(sre::SpriteBatch::SpriteBatchBuilder& spriteBatchBuilder)
	{
		_debugSprite.setScale(size * 0.01f); //Needs to be scaled down because the base sprite is 100x100
		
		DebugShape::RenderDebugShape(spriteBatchBuilder);
	}
}
