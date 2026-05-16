#pragma once

#include "ChaosEngine.h"
#include "GUIComponent.h"

using namespace ChaosEngine;

class Gameobject;

class MainMenuController : public GUIComponent {
public:
	MainMenuController(GameObject* gameObject);
	~MainMenuController();

	void onGui() override;


private:
	void onStartButtonClicked();
	void onQuitButtonClicked();

	void renderHeadline(ImVec2& windowSize);
	void renderStartButton(ImVec2& windowSize);
	void renderQuitButton(ImVec2& windowSize);
};