#include "Component.h"
#include <ChaosEngine.h>
#include <sre/SpriteBatch.hpp>

namespace ChaosEngine {
    Component::Component(GameObject* gameObject)
        :gameObject(gameObject)
    {
    }

    void Component::start(){
    }

    void Component::renderSprite(sre::SpriteBatch::SpriteBatchBuilder& spriteBatchBuilder) {

    }

    void Component::update(float deltaTime) {

    }

    void Component::initialize(picojson::value& serializedData) {
        name = serializedData.get("name").get<std::string>();
        auto localPos = serializedData.get("localPosition").get<picojson::array>();
        // static_cast converts the values into the desired type (in this case double -> float)
        // sets the values for positioning of localPosition based on component/gameobject
        // could be useful for the slap
        localPosition.x = static_cast<float>(localPos[0].get<double>());
        localPosition.y = static_cast<float>(localPos[1].get<double>());
    }

    GameObject* Component::getGameObject() {
        return gameObject;
    }

    bool Component::keyEvent(SDL_Event& event) {
        return false;
    }

    bool Component::mouseEvent(SDL_Event& event) {
        return false;
    }

    glm::vec2 Component::getLocalInGlobalSpace()
    {
        glm::vec2 globalPosition = localPosition;
        CHAOSENGINE->RotatePointDegrees(globalPosition, gameObject->getRotation());
        return getGameObject()->getPosition() + globalPosition;
    }

    /*void Component::render(sre::SpriteBatch::SpriteBatchBuilder& spriteBatchBuilder) {
        
    }*/
}

