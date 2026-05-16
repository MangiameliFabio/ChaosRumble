#pragma once

#include <picojson.h>
#include <SDL_events.h>
#include "GameObject.h"
#include <ChaosEngine.h>
#include <sre/SpriteBatch.hpp>

namespace ChaosEngine {
    class Component {                                           
    public:
        Component(GameObject* gameObject);
        virtual ~Component() = default;

        virtual void initialize(picojson::value& serializedData);

        GameObject* getGameObject();

        virtual void start();

        virtual bool keyEvent(SDL_Event& event);            

        virtual bool mouseEvent(SDL_Event& event);

        virtual void renderSprite(sre::SpriteBatch::SpriteBatchBuilder& spriteBatchBuilder);

        virtual void update(float deltaTime);

        std::string& getName() { return name; };
        void setName(const std::string& newName) { name = newName; };

        glm::vec2 getLocalPosition();
        void setLocalPosition(glm::vec2 localPosition);

        glm::vec2 getLocalInGlobalSpace();

    protected:
        GameObject* gameObject;

        friend class GameObject;

    private:
        glm::vec2 localPosition = { 0.f, 0.f };
        std::string name = "_";
    };
}

