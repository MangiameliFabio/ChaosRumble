#pragma once

#include "Component.h"
#include "HitFeedback.h"

#include <glm/glm.hpp>
#include <SDL.h>
#include <memory>
#include <chrono>

namespace ChaosEngine {
    class PhysicsComponent; // Forward declaration
    class AudioPlayerComponent;

    class MovementComponent : public Component {
    public:
        explicit MovementComponent(GameObject* gameObject, float speed = 150.0f);

        void update(float deltaTime) override;
        bool keyEvent(SDL_Event& event) override;
        void start() override;

        void initialize(picojson::value& serializedData) override;
        bool handleOverlap(GameObject* gameObject);
        void slapAttack();
        void takeEnemyDamage(int damageReceived);
        int getHealth();

        void spawnHitFeedback(HitFeedback::Type feedbackType, const glm::vec2& pos);

    private:

        AudioPlayerComponent* slapSound = nullptr;
        AudioPlayerComponent* playerHitSound = nullptr;
        AudioPlayerComponent* swingSound = nullptr;

        glm::vec2 movement;
        glm::vec2 dirToMouse;

        float speed;

        int health = 5;
        int score = 0;

        std::chrono::high_resolution_clock::time_point lastLogTime;
    };
}
