#pragma once

#include "sre/Sprite.hpp"
#include "sre/SpriteBatch.hpp"

namespace ChaosEngine {
    class DebugShape {
    public:
        DebugShape();
        ~DebugShape();
        
        virtual void RenderDebugShape(sre::SpriteBatch::SpriteBatchBuilder& spriteBatchBuilder);

        void setSprite(const sre::Sprite& sprite) { _debugSprite = sprite; }
        sre::Sprite getSprite() { return _debugSprite; }

        void setPosition(const glm::vec2& newPos) { _debugSprite.setPosition(newPos); }
        const glm::vec2& getPosition() { return _debugSprite.getPosition(); };

        void setScale(const glm::vec2& newScale) { _debugSprite.setScale(newScale); }
        const glm::vec2& getScale() { return _debugSprite.getScale(); }

        void setRotation(const float newRotation) { _debugSprite.setRotation(newRotation); }
        const float getRotation() { return _debugSprite.getRotation(); }

        void setColor(const glm::vec4&& color) { _debugSprite.setColor(color); }
        void setColor(glm::vec4& color) { _debugSprite.setColor(color); }

        const glm::vec2 getColor() { return _debugSprite.getColor(); }

        void setHidden(bool hidden);

        static std::vector<DebugShape*> debugShapesList;

    protected:
        sre::Sprite _debugSprite;
    };
}