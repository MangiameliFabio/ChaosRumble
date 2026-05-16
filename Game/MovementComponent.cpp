#include "MovementComponent.h"
#include <sre/Log.hpp>
#include <chrono>
#include <Physics/PhysicsComponent.h>
#include "AnimationComponent.h"
#include "EnemyComponent.h"
#include "ChaosRumble.h"
#include "AudioPlayerComponent.h"

namespace ChaosEngine {
    MovementComponent::MovementComponent(GameObject* gameObject, float speed)
        : Component(gameObject), speed(speed), movement(0.0f, 0.0f), lastLogTime(std::chrono::high_resolution_clock::now()) {
    
    }
    void MovementComponent::start() {
        playerHitSound = gameObject->getComponentByName<AudioPlayerComponent>("playerHit").get();
        slapSound = gameObject->getComponentByName<AudioPlayerComponent>("slap").get();
        swingSound = gameObject->getComponentByName<AudioPlayerComponent>("swing").get();
    }

    void MovementComponent::update(float deltaTime) {
        if (!gameObject) return;

        auto physComponent = getGameObject()->getComponent<PhysicsComponent>();
        auto animationComponent = getGameObject()->getComponent<AnimationComponent>();

        if (physComponent != nullptr) {
            if (glm::length(movement) > 0.0f) {
                movement = glm::normalize(movement);
                //LOG_INFO("Normalized movement: %f", movement);
            }
            glm::vec2 velocity = movement * speed;
            physComponent->setVelocity(velocity);

            if (velocity.x != 0 || velocity.y != 0) {
                animationComponent->PlayAnimation("playerWalk", true, 1);
            } else {
                animationComponent->PlayAnimation("playerIdle", true, 1);
            }
        }
        else {
            
            
            
            LOG_ERROR("PhysicsComponent is nullptr for GameObject");
        }

        glm::vec2 position = gameObject->getPosition();
        //debugShape->SetPosition(position);

        int mouseX, mouseY;
        SDL_GetMouseState(&mouseX, &mouseY);

        // Get the window dimensions
        int windowWidth, windowHeight;
        SDL_Window* focusedWindow = SDL_GetMouseFocus();
        SDL_GetWindowSize(focusedWindow, &windowWidth, &windowHeight);

        // Converting mouse position to match the coordinate system of the game, ensuring (0,0) being bottom left corner
        glm::vec2 mousePosition(mouseX, windowHeight - mouseY);
            
        // Calculate direction and angle, then convert to degree's to give a proper float value
        dirToMouse = mousePosition - position;
        float angleToMouse = glm::atan(dirToMouse.y, dirToMouse.x);
        float angleInDegrees = glm::degrees(angleToMouse);
        gameObject->setRotation(angleInDegrees);

    }

    bool MovementComponent::keyEvent(SDL_Event& event) {
        static bool isWKeyPressed = false; static bool isAKeyPressed = false; static bool isSKeyPressed = false; static bool isDKeyPressed = false;

        if (event.type == SDL_KEYDOWN || event.type == SDL_KEYUP) {
            bool isKeyPressed = (event.type == SDL_KEYDOWN);
            bool isKeyUp = (event.type == SDL_KEYUP);

            switch (event.key.keysym.sym) {
            case SDLK_w:
                isWKeyPressed = isKeyPressed;
                break;
            case SDLK_a:
                isAKeyPressed = isKeyPressed;
                break;
            case SDLK_s:
                isSKeyPressed = isKeyPressed;
                break;
            case SDLK_i:
                Engine::GetInstance()->sceneManager->transitionToScene("GameOver");
                break;
            case SDLK_d:
                isDKeyPressed = isKeyPressed;
                break;
            
            default:
                break;
            }

            //Updating movement by using if statements for each key press check to ensure the right values for all 8 directions, but also to have the character not move when pressing opposing keys.
            movement = glm::vec2(0.0f, 0.0f);
            if (isWKeyPressed) movement.y += 1.0f;
            if (isAKeyPressed) movement.x -= 1.0f;
            if (isSKeyPressed) movement.y -= 1.0f;
            if (isDKeyPressed) movement.x += 1.0f;
		}
        if (event.type == SDL_MOUSEBUTTONDOWN) {
            //LOG_INFO("Mouse button down event received: button = %d", event.button.button);
            if (event.button.button == SDL_BUTTON_LEFT) {
                slapAttack();
            }

        }

        
        return false;
    }


    void MovementComponent::slapAttack() {
        LOG_INFO("Trying to find enemies");

        if(swingSound)
            swingSound->playSound();
        
        glm::vec2 playerPosition = gameObject->getPosition();
        std::vector<GameObject*> enemies = Engine::GetInstance()->findGameObjectsByName("Enemy");
        float AreaOfEffect = 150.0f;
		float currentPlayerRotation = gameObject->getRotation();
        glm::vec2 playerForwardVector = glm::vec2(cos(glm::radians(currentPlayerRotation)), sin(glm::radians(currentPlayerRotation)));

        bool hit = false;

        for (auto enemy : enemies) {
            if (!enemy) continue;
            glm::vec2 enemyPosition = enemy->getPosition();
            float distance = glm::distance(playerPosition, enemyPosition);

            if (distance <= AreaOfEffect) {
                LOG_INFO("Enemy within AOE, Distance: %f", distance);
                glm::vec2 directionToEnemy = enemyPosition - playerPosition;
                float dotProduct = glm::dot((playerForwardVector),(directionToEnemy));

                if (dotProduct > 0) {
                    LOG_INFO("Enemy is in front of player, dealing damage");
                    auto enemyComponent = enemy->getComponent<EnemyComponent>();
                    enemyComponent->takeDamage(1);
					enemyComponent->setBouncing(true);

                    ChaosRumble::GetInstance()->spawnHitFeedback(HitFeedback::Type::SLAP, enemyPosition);

                    if (slapSound)
                        slapSound->playSound();

                    hit = true;
                }
            }
        }

        if (!hit) {
            ChaosRumble::GetInstance()->spawnHitFeedback(HitFeedback::Type::MISS, getGameObject()->getPosition() + glm::normalize(dirToMouse) * 50.f);
            return;
        }
    }

    bool MovementComponent::handleOverlap(GameObject* gameobject)
    {
        return false;
    }

    void MovementComponent::takeEnemyDamage(int damageReceived)
    {
        health -= damageReceived;
        LOG_INFO("Player took %d damage, remaining health: %d", damageReceived, health);
        if (playerHitSound)
            playerHitSound->playSound();

        if (health <= 0) {
            LOG_INFO("Player has been defeated!");
            getGameObject()->free();
            Engine::GetInstance()->sceneManager->transitionToScene("GameOver");
        }
    }
    
	int MovementComponent::getHealth() {
		return health;
	}

    void MovementComponent::initialize(picojson::value& serializedData) {
        if (serializedData.contains("speed")) {
            speed = serializedData.get("speed").get<double>();
        }
    }
}