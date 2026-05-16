#include "GameObject.h"
#include "Component.h"

#include <picojson.h>

namespace ChaosEngine {
    GameObject::GameObject(picojson::value& serializedData)
    {
        auto newPosition = serializedData.get("position").get<picojson::array>();
        auto newScale = serializedData.get("position").get<picojson::array>();

        _position.x = newPosition[0].get<double>();
        _position.y = newPosition[1].get<double>();

        _scale.x = newScale[0].get<double>();
        _scale.y = newScale[1].get<double>();

        _rotation = serializedData.get("rotation").get<double>();
    }

    GameObject::~GameObject() {
        // remove reference to this in components
        for (std::shared_ptr<Component> c : _components) {
            c->gameObject = nullptr;
        }
    }

    void GameObject::addChild(std::shared_ptr<GameObject> p_object) {
        p_object->_parent = _self;
        _children.push_back(p_object);
    }

    void GameObject::initialize(const picojson::value& serializedData)
    {
        auto newPosition = serializedData.get("position").get<picojson::array>();
        auto newScale = serializedData.get("scale").get<picojson::array>();

        _position.x = newPosition[0].get<double>();
        _position.y = newPosition[1].get<double>();

        _scale.x = newScale[0].get<double>();
        _scale.y = newScale[1].get<double>();

        _rotation = serializedData.get("rotation").get<double>();
    }

    bool GameObject::removeComponent(std::shared_ptr<Component> component) {
        auto comp = std::find(_components.begin(), _components.end(), component);
        if (comp != _components.end()) {
            _components.erase(comp);
        }
        return false;
    }

    void GameObject::free()
    {
        markedForDeletion = true;
    }

    const glm::vec2& GameObject::getPosition() const {
        return _position;
    }

    void GameObject::setPosition(const glm::vec2& position) {
        _position = position;
    }

    float GameObject::getRotation() const {
        return _rotation;
    }

    void GameObject::setRotation(const float rotation) {
        _rotation = rotation;
    }

    const glm::vec2& GameObject::getScale()
    {
        return _scale;
    }

    void GameObject::setScale(const glm::vec2& scale)
    {
        _scale = scale;
    }

    void GameObject::start()
    {
        for (auto& component : _components)
            component->start();

        for (auto& child : _children)
            child->start();
    }

    void GameObject::renderSprite(sre::SpriteBatch::SpriteBatchBuilder& spriteBatchBuilder) {
        for (auto& component : _components) {
            component->renderSprite(spriteBatchBuilder);
        }
    }

    void GameObject::update(float deltaTime) {
        for (auto& component : _components)
            component->update(deltaTime);

        for (auto& child : _children)
            child->update(deltaTime);
    }

    void GameObject::keyEvent(SDL_Event& e) {
        for (auto& component : _components)
            component->keyEvent(e);

        for (auto& child : _children)
            child->keyEvent(e);
    }

    void GameObject::mouseEvent(SDL_Event& e) {
        for (auto& component : _components)
            component->mouseEvent(e);

        for (auto& child : _children)
            child->mouseEvent(e);
    }

    const std::list<std::shared_ptr<Component>>& GameObject::getComponents() {
        return _components;
    }

    const std::string& GameObject::getName() const {
        return name;
    }
}