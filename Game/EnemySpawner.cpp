#include "EnemySpawner.h"

#include <fstream>
#include <iostream>
#include <picojson.h> 
#include <string>
#include <vector>
#include <Physics/PhysicsComponent.h>
#include "sre/SpriteAtlas.hpp"
#include "./EnemyComponent.h"
#include "AudioPlayerComponent.h"
#include <ChaosEngine.h>
#include <random>
#include <Debug/DebugCircle.h>
#include <SpriteComponent.h>
#include <AnimationComponent.h>

namespace ChaosEngine {
    EnemySpawner::EnemySpawner(GameObject* gameObject) : Component(gameObject), engineInstance(Engine::GetInstance()) 
    {
        if (!engineInstance) {
            std::cerr << "Engine instance is null" << std::endl;
        }
        
    }

    EnemySpawner::~EnemySpawner() {}

    void EnemySpawner::update(float deltaTime)
    {
        if (gameObject->markedForDeletion) return;

        if (currentSpawnCd >= spawnCd) {
            createEnemy();
            currentSpawnCd = 0.f;

            if (spawnCd > 0.5) {
                spawnCd -= 0.05;
            }
        }
        else {
            currentSpawnCd += deltaTime;
        }

    }

    void EnemySpawner::initialize(picojson::value& serializedData)
    {
        generateSpawnPoints();
    }


    void EnemySpawner::generateSpawnPoints()
    {   
        glm::vec2 windowSize = Engine::GetInstance()->GetScreenSize();

        float offset = 25.f;
        float amountSpawnsX = 10.f;
        float spawnDistX = windowSize.x / amountSpawnsX;

        for (float i = spawnDistX; i <= windowSize.x - offset; i += spawnDistX)
        {
            spawnPoints.push_back({ i, windowSize.y - offset });
            spawnPoints.push_back({ i, +offset });
        }

        float amountSpawnsY = 5.f;
        float spawnDistY = windowSize.y / amountSpawnsY;

        for (float i = spawnDistY; i <= windowSize.y - offset; i += spawnDistY)
        {
            spawnPoints.push_back({ windowSize.x - offset, i });
            spawnPoints.push_back({ +offset, i });
        }
        
    }

    void EnemySpawner::createEnemy()
    {
        if (!engineInstance) {
            std::cerr << "Cannot create enemy: Engine instance is null." << std::endl;
            return;
        }

        auto enemy = engineInstance->CreateGameObject(std::string("Enemy"));
        if (!enemy) {
            std::cerr << "Failed to create enemy GameObject!" << std::endl;
            return;
        }

        enemy->setScale({ 1.4, 1.4 });

        auto physComponent = enemy->addComponent<PhysicsComponent>();
        if (physComponent != nullptr) {
            physComponent->setMass(50.0f);
            glm::vec2 fixedVelocity = { 10.0f, 20.0f };
            physComponent->setVelocity(fixedVelocity);
            physComponent->collisionLayer.setCollisionLayerMask("01000000");
            physComponent->isTrigger = true;
        }

        auto coll_shape = physComponent->createCollisionMesh<CircleCollisionMesh>();
        coll_shape->setRadius(40.f);
        
        auto enemyComponent = enemy->addComponent<EnemyComponent>();
        //auto spriteComponent = enemy->addComponent<SpriteComponent>();
        auto animationComponent = enemy->addComponent<AnimationComponent>();

        auto collideSoundComp = enemy->addComponent<AudioPlayerComponent>();
        collideSoundComp->setName("collide");
        collideSoundComp->loadSound("Data/Audio/collide.wav");
        collideSoundComp->setVolume(40);
		
        picojson::object animObj;
        animObj["name"] = picojson::value("enemyIdle"); 
        animObj["localPosition"] = picojson::value(picojson::array{ picojson::value(0.0), picojson::value(0.0) });
        animObj["spriteSheet"] = picojson::value("Data/Sprites/CharacterSpriteSheet.json");  
        animObj["loop"] = picojson::value(true);

        picojson::value animData(animObj);
        animationComponent->initialize(animData);
        enemy->setPosition(getRandomSpawnLocation());

    }

    glm::vec2 EnemySpawner::getRandomSpawnLocation() {
        
        if (spawnPoints.empty()) {
            std::cerr << "Error: No spawn points available!" << std::endl;
            return glm::vec2(0, 0); // Return a default value or handle appropriately
        }

        int rand = getRandValue(0, spawnPoints.size() - 1);
        return spawnPoints[rand];
    }

    float EnemySpawner::getRandValue(int min, int max)
    {
        std::random_device rd;
        std::mt19937 generator(rd());
        std::uniform_int_distribution<> distribution(min, max);

        return static_cast<float>(distribution(generator));
    }
}

