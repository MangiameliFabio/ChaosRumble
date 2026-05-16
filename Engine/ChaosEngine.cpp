#include "ChaosEngine.h"

#include "GameObject.h"

#include "sre/RenderPass.hpp"
#include "Debug/DebugShape.h"
#include "Physics/PhysicsComponent.h"
#include "Physics/PhysicsEngine.h"
#include "SpriteComponent.h"
#include "AnimationComponent.h"
#include "AudioPlayerComponent.h"

#include "../Game/HUD.h"
#include <../Game/MovementComponent.h>
#include "../Game/WorldScript/PhysicsTest.h"
#include "../Game/MainMenuController.h"
#include "../Game/DebugDisplay.h"
#include "../Game/GameOverController.h"
#include "../Game/EnemySpawner.h"

#include <random>
#include <fstream>
#include <iostream>
#include <glm/glm.hpp>

namespace ChaosEngine {
	Engine* Engine::_instance = nullptr;

	Engine::Engine() {
		assert(_instance == nullptr && " Only one instance of ChaosEngine::Engine allowed!");
		_instance = this;

		_root = std::make_shared<GameObject>();
		_root->name = "root";

		sceneManager = std::make_shared<SceneManager>();
	}

	glm::vec2 Engine::GetScreenSize() const
	{
		return WIN_SIZE;
	}

	void Engine::Init() {
		// initializes random generator
		std::srand(std::time(nullptr));

		_camera.setWindowCoordinates();

		auto fonts = ImGui::GetIO().Fonts;
		fonts->AddFontDefault();
		auto fontName = "Data/Assets/MansalvaRegular.ttf";

		baseFont = fonts->AddFontFromFileTTF(fontName, 42);
		headlineFont = fonts->AddFontFromFileTTF(fontName, 180);
		buttonFont = fonts->AddFontFromFileTTF(fontName, 90);

		fonts->Build();

		_debugSpritesAtlas = sre::SpriteAtlas::create("Data/Sprites/DebugShapes.json",
			"Data/Sprites/DebugShapes.png");

		spriteAtlas = sre::SpriteAtlas::create("Data/Sprites/CharacterSpriteSheet.json", 
			"Data/Sprites/CharacterSpriteSheet.png");

		effectSpriteAtlas = sre::SpriteAtlas::create("Data/Sprites/SlapAndMissSprites.json",
			"Data/Sprites/SlapAndMissSprites.png");

		auto bg = sre::Texture::create()
			.withFile("Data/Assets/gameBackground.bmp")
			.build();

		background = sre::SpriteAtlas::createSingleSprite(bg, "background", {0,0});
	}

	void Engine::ProcessEvents(SDL_Event& event) {
		_root->keyEvent(event);
	}

	void Engine::ProcessMouseEvents(SDL_Event& event) {
		_root->mouseEvent(event);
	}

	void Engine::Update(float deltaTime) {
		dTime = deltaTime;

		PhysicsEngine::GetInstance()->step(deltaTime);

		CheckForObjNeedingStart();

		++frame;
		time += deltaTime;
		_root->update(deltaTime);

		//std::cout << 1.0 / deltaTime << std::endl;

		for (auto animComponent : AnimationComponent::animationComponentList) {
			animComponent->Update(deltaTime);
		}

		DeleteGameObjects(_root.get());

		sceneManager->loadScene();
	}

	void Engine::Render()
	{
		sre::RenderPass renderPass = sre::RenderPass::create()
			.withCamera(_camera)
			.withClearColor(true, { 0.15f, 0.55f, .03f, 1 })
			.build();

		sre::SpriteBatch::SpriteBatchBuilder spriteBatchBuilder = sre::SpriteBatch::create();

		// for debugging
		int spriteCount = 0;
		// SpriteComponent
		for (auto spriteComponent : SpriteComponent::spriteComponentList)
		{
			spriteComponent->renderSprite(spriteBatchBuilder);
			spriteCount++;
		}

		// render Animation Componenents
		//for (auto animComponent : AnimationComponent::animationComponentList) {
		//	animComponent->renderSprite(spriteBatchBuilder);
		//}

		// debugshapes
		for (auto debugShape : DebugShape::debugShapesList)
		{
			debugShape->RenderDebugShape(spriteBatchBuilder);
			spriteCount++;
		}

		auto spriteBatch = spriteBatchBuilder.build();

		renderPass.draw(spriteBatch);

		for (auto comp : GUIComponent::guiComponentList) {
			comp->onGui();
		}
	}

	void Engine::CheckForObjNeedingStart()
	{
		if (objectsForStart.empty()) return;

		auto temp = objectsForStart;

		for (auto obj : temp) {
			obj->start();
		}

		objectsForStart.clear();
	}

	bool Engine::DeleteGameObjects(GameObject* obj)
	{
		if (obj->markedForDeletion) {
			return true;
		}

		for (auto it = obj->_children.begin(); it != obj->_children.end(); ) {
			if (DeleteGameObjects(it->get())) {
				it = obj->_children.erase(it);
			}
			else {
				++it;
			}
		}

		return false;
	}

	int Engine::randIntRange(int min, int max)
	{
		min + static_cast<float>(std::rand()) / static_cast<float>(RAND_MAX) * (max - min);
		return min + std::rand() % (max - min + 1);
	}

	float Engine::randFloatRange(float min, float max)
	{
		return min + static_cast<float>(std::rand()) / static_cast<float>(RAND_MAX) * (max - min);
	}

	GameObject* Engine::CreateGameObject(std::string name) {
		auto ret = std::make_shared<GameObject>();
		ret->_self = ret;
		ret->_parent = _root;
		ret->name = name;
		_root->addChild(ret);

		objectsForStart.push_back(ret.get());

		return ret.get();
	}

	GameObject* Engine::CreateGameObject(const picojson::value& serializedData)
	{
		GameObject* newObj = CreateGameObject(serializedData.get("name").get<std::string>());

		newObj->initialize(serializedData);

		auto data = serializedData.get("components").get<picojson::array>();

		for (auto d : data) {
			std::string typeId = d.get("typeId").get<std::string>();

			if (typeId == "PHYSICS_COMPONENT") {
				newObj->addComponentByJSON<PhysicsComponent>(d.get("serializedData"));
			} else if (typeId == "ANIMATION_COMPONENT") {
				newObj->addComponentByJSON<AnimationComponent>(d.get("serializedData"));
			} else if (typeId == "SPRITE_COMPONENT") {
				newObj->addComponentByJSON<SpriteComponent>(d.get("serializedData"));
			} else if (typeId == "PHYSICS_TEST") {
				newObj->addComponentByJSON<PhysicsTest>(d.get("serializedData"));
			} else if (typeId == "MOVEMENT_COMPONENT") {
				newObj->addComponentByJSON<MovementComponent>(d.get("serializedData"));
			} else if (typeId == "HUD_COMPONENT") {
				newObj->addComponentByJSON<HUD>(d.get("serializedData"));
			} else if (typeId == "AUDIO_PLAYER_COMPONENT") {
				newObj->addComponentByJSON<AudioPlayerComponent>(d.get("serializedData"));
			} else if (typeId == "MAIN_MENU_CONTROLLER") {
				newObj->addComponentByJSON<MainMenuController>(d.get("serializedData"));
			} else if (typeId == "GAME_OVER_CONTROLLER") {
				newObj->addComponentByJSON<GameOverController>(d.get("serializedData"));
			} else if (typeId == "DEBUG_DISPLAY") {
				std::cout << "this runs" << std::endl;
				newObj->addComponentByJSON<DebugDisplay>(d.get("serializedData"));
			} else if (typeId == "ENEMY_SPAWNER") {
				newObj->addComponentByJSON<EnemySpawner>(d.get("serializedData"));
			}
			
		}

		return newObj;
	}

	glm::vec2 Engine::RotatePointRadians(glm::vec2 point, float angle)
	{
		return {
		point.x * std::cos(angle) - point.y * std::sin(angle),
		point.x * std::sin(angle) + point.y * std::cos(angle)
		};
	}

	//Find a singular game object by name
	GameObject* Engine::findGameObjectByName(const std::string& name) {
		auto gameObjects = _root->getChildren();
		for (const auto& gameObjectPtr : gameObjects) {
			GameObject* gameObject = gameObjectPtr.get();
			if (gameObject && gameObject->getName() == name) {
				return gameObject;
			}
		}
		return nullptr;
	}

	//Find all objects by a given name and return them in a vector
	std::vector<GameObject*> Engine::findGameObjectsByName(const std::string& name) {
		std::vector<GameObject*> matchingGameObjects;
		auto gameObjects = _root->getChildren();
		for (const auto& gameObjectPtr : gameObjects) {
			GameObject* gameObject = gameObjectPtr.get();
			if (gameObject && gameObject->getName() == name) {
				matchingGameObjects.push_back(gameObject);
			}
		}
		return matchingGameObjects;
	}
	
	glm::vec2 Engine::RotatePointDegrees(glm::vec2 point, float angle)
	{
		float radians = glm::radians(angle);

		return RotatePointRadians(point, radians);
	}
}
