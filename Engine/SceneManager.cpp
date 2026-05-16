#include "SceneManager.h"
#include "ChaosEngine.h"
#include "GameObject.h"

#include "picojson.h"

#include <fstream>
#include <iostream>

namespace ChaosEngine {
	void SceneManager::transitionToScene(const std::string& sceneName)
	{
		_sceneLoaded = false;
		_currentSceneName = sceneName;

		auto root = Engine::GetInstance()->GetRoot();

		for (auto obj : root->getChildren()) {
			obj->free();
		}
	}

	void SceneManager::loadScene()
	{
		if (_sceneLoaded) return;

		std::string scenePath = "Data/Scenes/" + _currentSceneName + ".json";

		SetUpScene(scenePath);

		_sceneLoaded = true;
	}

	void SceneManager::SetUpScene(const std::string& path)
	{
		// Read the JSON file content
		std::ifstream file(path, std::ios::in);
		if (!file.is_open()) {
			std::cerr << "Could not open the file!" << std::endl;
			return;
		}

		std::string jsonContent((std::istreambuf_iterator<char>(file)),
			std::istreambuf_iterator<char>());

		// Parse JSON using picojson
		picojson::value v;
		std::string err = picojson::parse(v, jsonContent);
		if (!err.empty()) {
			std::cerr << "JSON parsing error: " << err << std::endl;
			return;
		}

		// Ensure the "GameObjects" key exists and is an array
		if (!v.get("gameObjects").is<picojson::array>()) {
			std::cerr << "Invalid JSON structure: expected an array under 'GameObjects'." << std::endl;
			return;
		}

		// Iterate over each element in the "GameObjects" array
		auto rootArray = v.get("gameObjects").get<picojson::array>();

		// Check if the array is empty
		if (rootArray.empty()) {
			std::cerr << "The 'gameObjects' array is empty." << std::endl;
		}
		else {
			for (const auto& value : rootArray) {
				if (!value.is<picojson::object>()) {
					std::cerr << "Invalid element: expected an object in the 'GameObjects' array." << std::endl;
					continue;
				}
				Engine::GetInstance()->CreateGameObject(value);
			}
		}
	}
}
