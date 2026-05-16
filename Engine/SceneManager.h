#pragma once
#include <string>

namespace ChaosEngine {
	class SceneManager {
	public:
		SceneManager(){}
		~SceneManager() = default;

		void transitionToScene(const std::string& sceneName);
		void loadScene();
		void SetUpScene(const std::string& path);

	private:
		std::string _currentSceneName = "";
		bool _sceneLoaded = false;
	};
}