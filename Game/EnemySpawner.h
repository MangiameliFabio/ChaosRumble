#pragma once

#include "Component.h"

namespace ChaosEngine {
	class EnemySpawner : public Component {
	public:
		EnemySpawner(GameObject* gameObject);
		~EnemySpawner();

		void update(float deltaTime) override;
		void initialize(picojson::value& serializedData) override;

	private:
		void generateSpawnPoints();
		void createEnemy();

		std::vector<glm::vec2> spawnPoints;
		std::vector<std::string> spritePath;

		glm::vec2 getRandomSpawnLocation();

		float getRandValue(int min, int max);

		Engine* engineInstance;

		float spawnCd = 2.f;
		float currentSpawnCd = 0.f;
		
	};
}
