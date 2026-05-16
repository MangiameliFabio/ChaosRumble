#pragma once

#include "Component.h"


namespace ChaosEngine {
	class AudioPlayerComponent;

	class EnemyComponent : public Component {
	public:
		EnemyComponent(GameObject* gameObject);
		~EnemyComponent();

		void start() override;
		void update(float deltaTime) override;

		void onCollision(GameObject* gameObject);
		void takeDamage(int damageReceived);
		void handleOverlap(GameObject* gameObject);
		void setBouncing(bool isBouncing);

	private:
		bool checkIfOutOfScreen();
		
		AudioPlayerComponent* collideSound = nullptr;

		int health = 5;
		bool isBouncing = false;

	};
}

