#include "DebugShape.h"
#include "sre/SpriteAtlas.hpp"

namespace ChaosEngine {
    std::vector<DebugShape*> DebugShape::debugShapesList;

    DebugShape::DebugShape() {
        debugShapesList.push_back(this);
    }

    DebugShape::~DebugShape()
    {
        auto it = std::find(debugShapesList.begin(), debugShapesList.end(), this);

        if (it != debugShapesList.end()) {
            debugShapesList.erase(it);
        }
    }

    void DebugShape::RenderDebugShape(sre::SpriteBatch::SpriteBatchBuilder &spriteBatchBuilder) {
        _debugSprite.setOrderInBatch(1);

        spriteBatchBuilder.addSprite(_debugSprite);
    }


    void DebugShape::setHidden(bool hidden)
    {
        glm::vec4 color = _debugSprite.getColor();

        if (hidden) {
            color.w = 0.f;
            _debugSprite.setColor(color);
        }
        else {
            color.w = 1.f;
            _debugSprite.setColor(color);
        }
    }
}