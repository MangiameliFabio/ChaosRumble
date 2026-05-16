#include "ChaosRumble.h"
#include <cassert>
#include <SpriteComponent.h>
#include <AudioPlayerComponent.h>

ChaosRumble* ChaosRumble::_instance = nullptr;

ChaosRumble::ChaosRumble()
{
	assert(_instance == nullptr && " Only one instance of ChaosRumble allowed!");
	_instance = this;
}

void ChaosRumble::InitGame()
{
	score = 0;
}

void ChaosRumble::spawnHitFeedback(HitFeedback::Type feedbackType, const glm::vec2& pos)
{
    auto obj = Engine::GetInstance()->CreateGameObject(std::string("HitFeedback"));
    obj->setPosition(pos);

    auto sprite = obj->addComponent<SpriteComponent>();
    switch (feedbackType) {
    case HitFeedback::Type::MISS:
        sprite->spritePath = "missEffect.png";

        break;
    case HitFeedback::Type::SLAP:
        sprite->spritePath = "slapEffect.png";

        break;
    case HitFeedback::Type::KILL:
        sprite->spritePath = "slapEffect.png";

        auto deathSound = obj->addComponent<AudioPlayerComponent>();
        deathSound->setName("deathSound");
        deathSound->loadSound("Data/Audio/enemyDeath.wav");
        deathSound->setVolume(40.f);
        deathSound->playSound();
        break;
    }
    sprite->spriteName = "effect";
    sprite->SetupSprite();

    obj->addComponent<HitFeedback>();
}
