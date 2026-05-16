#pragma once

#include "picojson.h"
#include "glm/glm.hpp"
#include "SDL_events.h"
#include <list>
#include "sre/SpriteBatch.hpp"

namespace ChaosEngine {
    class Component;

    class GameObject {
        friend class Engine;

    public:
        GameObject() = default;
        GameObject(picojson::value& serializedData);
        ~GameObject();

        template <class T>
        std::shared_ptr<T> addComponent();

        void addChild(std::shared_ptr<GameObject>);

        template <class T>
        std::shared_ptr<Component> addComponentByJSON(picojson::value& serializedData);

        template <class T>
        std::shared_ptr<T> getComponent();

        template <class T>
        std::shared_ptr<T> getComponentByName(std::string name);

        void initialize(const picojson::value& serializedData);
        bool removeComponent(std::shared_ptr<Component> component);

        void free();

        void start();
        void update(float deltaTime);
        void keyEvent(SDL_Event& e);
        void mouseEvent(SDL_Event& e);

        void renderSprite(sre::SpriteBatch::SpriteBatchBuilder& spriteBatchBuilder);

        const glm::vec2& getPosition() const;

        void setPosition(const glm::vec2& position);

        float getRotation() const;

        void setRotation(const float rotation);

        const glm::vec2& getScale();

        void setScale(const glm::vec2& scale);
        
        const std::list<std::shared_ptr<Component>>& getComponents();

        // Get children method
        const std::list<std::shared_ptr<GameObject>>& getChildren() const {
            return _children;
        }

        const std::string& getName() const;

        std::string name = "_";

        bool markedForDeletion = false;

    private:
        std::weak_ptr<GameObject> _parent;
        std::weak_ptr<GameObject> _self;

        std::list<std::shared_ptr<GameObject>> _children = {};
        std::list<std::shared_ptr<Component>> _components = {};

        glm::vec2 _position = {0.f, 0.f};
        glm::vec2 _scale = {1.f, 1.f};
        float _rotation = 0.f;
    };

    template <class T>
    inline std::shared_ptr<T> ChaosEngine::GameObject::addComponent() {
        auto obj = std::shared_ptr<T>(new T(this));
        _components.push_back(obj);

        return obj;
    }

    template<class T>
    inline std::shared_ptr<Component> GameObject::addComponentByJSON(picojson::value& serializedData)
    {
        auto obj = std::shared_ptr<T>(new T(this));
        obj->initialize(serializedData);

        _components.push_back(obj);
        return obj;
    }

    template <class T>
    inline std::shared_ptr<T> GameObject::getComponent() {
        for (auto c : _components) {
            std::shared_ptr<T> res = std::dynamic_pointer_cast<T>(c);
            if (res != nullptr) {
                return res;
            }
        }
        return nullptr;
    }

    template <class T>
    inline std::shared_ptr<T> GameObject::getComponentByName(std::string name) {
        for (auto c : _components) {
            std::shared_ptr<T> res = std::dynamic_pointer_cast<T>(c);
            if (res == nullptr) continue;

            if (res->getName() != name) {
                continue;
            }
            return res;
        }
        return nullptr;
    }
}