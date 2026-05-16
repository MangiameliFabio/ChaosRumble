#include "EnemyComponent.h"
#include "ChaosEngine.h"
#include "GameObject.h"
#include <Physics/PhysicsComponent.h>
#include "MovementComponent.h"
#include "ChaosRumble.h"
#include "AudioPlayerComponent.h"
#include "AnimationComponent.h"


namespace ChaosEngine {
    EnemyComponent::EnemyComponent(GameObject* gameObject)
        : Component(gameObject)

    { 
    }

    EnemyComponent::~EnemyComponent() {

    }

    void EnemyComponent::start()
    {
        Component::start();
         
        auto physComponent = gameObject->getComponent<PhysicsComponent>();
 
        if (physComponent) {
            // Set the onOverlap callback for handling overlaps (e.g., with the player)
            physComponent->onOverlap = [this](GameObject* other) {
                return this->handleOverlap(other);
                };

            // Set the onCollision callback for handling collisions (e.g., with other enemies)
            physComponent->onCollision = [this](GameObject* other, glm::vec2 normal) {
                return this->onCollision(other);
                };
        }

        collideSound = gameObject->getComponentByName<AudioPlayerComponent>("collide").get();
    }

    void EnemyComponent::update(float deltaTime)
    {
        auto physComponent = gameObject->getComponent<PhysicsComponent>();
        auto animationComponent = getGameObject()->getComponent<AnimationComponent>();

        GameObject* player = Engine::GetInstance()->findGameObjectByName("Player");
		if (glm::length(physComponent->getVelocity()) <= 200) {
            isBouncing = false;
		}

        if (!isBouncing) {
            if (player != nullptr) {

                glm::vec2 playerPosition = player->getPosition();
                glm::vec2 enemyPosition = getGameObject()->getPosition();
                glm::vec2 direction = glm::normalize(playerPosition - enemyPosition);

                float enemySpeed = 160.0f;
                glm::vec2 velocity = direction * enemySpeed;

                
                if (physComponent) {
                    physComponent->setVelocity(velocity);
                }

                if (animationComponent) {
                    if (velocity.x != 0 || velocity.y != 0) {
                        animationComponent->PlayAnimation("enemyWalk", true, 1);
                    }
                    else {
                        animationComponent->PlayAnimation("enemyIdle", true, 1);
                    }
                }

                float angleRadians = std::atan2(direction.y, direction.x);
                float angleDegrees = glm::degrees(angleRadians);

                // Apply the rotation to the game object
                gameObject->setRotation(angleDegrees);
            }
        }
        

        if (checkIfOutOfScreen()) {
            getGameObject()->free();
        }
        
    }

    void EnemyComponent::handleOverlap(GameObject* gameobject)
    {
        if (gameobject->name == "Player") {
            getGameObject()->free();
            GameObject* player = Engine::GetInstance()->findGameObjectByName("Player");
            auto movementComponent = player->getComponent<MovementComponent>();
            movementComponent->takeEnemyDamage(1);
            //globals->spawnexplosion(gameobj->getposition());
        }
    }

    bool EnemyComponent::checkIfOutOfScreen()
    {
        glm::vec2 windowSize = Engine::GetInstance()->GetScreenSize();

        if (getGameObject()->getPosition().x <= 0.f - 50.f ||
            getGameObject()->getPosition().x >= windowSize.x + 50.f ||
            getGameObject()->getPosition().y <= 0.f - 50.f ||
            getGameObject()->getPosition().y >= windowSize.y + 50.f)
        {
            return true;
        }
        return false;
    }

    void EnemyComponent::onCollision(GameObject* gameObject)
    {
        auto physics = gameObject->getComponent<PhysicsComponent>();
        if (physics->movable == false) {
            if (collideSound)
                collideSound->playSound();

            return;
        }

        auto enemy = gameObject->getComponent<EnemyComponent>();
        if (enemy == nullptr || !enemy->isBouncing) { return; };

        if (collideSound)
            collideSound->playSound();

		health -= 1;
        if (health <= 0) {
            ChaosRumble::GetInstance()->score += 1;
            ChaosRumble::GetInstance()->spawnHitFeedback(HitFeedback::KILL, getGameObject()->getPosition());

            getGameObject()->free();
        }

		setBouncing(true);
    }

    void EnemyComponent::takeDamage(int damageReceived)
    {
        health -= damageReceived;
        LOG_INFO("Enemy took %d damage, remaining health: %d", damageReceived, health);
        auto physComponent = getGameObject()->getComponent<PhysicsComponent>();
        GameObject* player = Engine::GetInstance()->findGameObjectByName("Player");
        auto movementComponent = player->getComponent<MovementComponent>();

        if (health <= 0) {
            LOG_INFO("Enemy has been defeated!");
            ChaosRumble::GetInstance()->score += 1;
            ChaosRumble::GetInstance()->spawnHitFeedback(HitFeedback::KILL, getGameObject()->getPosition());

            getGameObject()->free();
        }
        else {
            physComponent->applyImpulse({glm::normalize(getGameObject()->getPosition() - player->getPosition()) * 1000.f});
        }
		
    }

	void EnemyComponent::setBouncing(bool isBouncing)
	{
		this->isBouncing = isBouncing;
	}

}

