#include "sre/SDLRenderer.hpp"
#include "sre/SpriteAtlas.hpp"

#include "ChaosEngine.h"
#include "Physics/PhysicsEngine.h"
#include "GameObject.h"
#include "EnemySpawner.h"
#include "ChaosRumble.h"

void ProcessEvents(SDL_Event& event);
void ProcessMouseEvents(SDL_Event& event);
void Update(float deltaTime);
void Render();

ChaosRumble game;
ChaosEngine::Engine engine;
ChaosEngine::PhysicsEngine physicsEngine;

glm::vec2 window_size = glm::vec2(800, 800);
std::shared_ptr<sre::SpriteAtlas> atlas;

int main() {
	engine.renderer.frameRender = Render;
	engine.renderer.frameUpdate = Update;
	engine.renderer.keyEvent = ProcessEvents;
	engine.renderer.mouseEvent = ProcessEvents;

	engine.renderer.setWindowSize(window_size);
	engine.renderer.setWindowTitle("ChaosRumble");
	// renderer.setWindowIcon()

	engine.renderer.init();

	engine.Init();
	//engine.sceneManager->transitionToScene("WeihaoTestScene");
	//engine.sceneManager->transitionToScene("BenjaminTestScene");
	//engine.sceneManager->transitionToScene("FabioTestScene");

	engine.sceneManager->transitionToScene("MainMenu");

	engine.renderer.startEventLoop();
}

void ProcessEvents(SDL_Event& event) { 
	engine.ProcessEvents(event);
}

void ProcessMouseEvents(SDL_Event& event) {
	engine.ProcessMouseEvents(event);
}

void Update(float deltaTime) {
	engine.Update(deltaTime);
}

void Render() {
	engine.Render();
}