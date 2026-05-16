#pragma once

#include "ChaosEngine.h"
#include "GUIComponent.h"

using namespace ChaosEngine;

class Gameobject;

class GameOverController : public GUIComponent {
public:
	GameOverController(GameObject* gameObject);
	~GameOverController();

	void onGui() override;


private:
	void onRestartButtonClicked();
	void onQuitButtonClicked();

	void renderHeadline(ImVec2& windowSize);
	void renderScore(ImVec2& windowSize);

	void renderRestartButton(ImVec2& windowSize);
	void renderQuitButton(ImVec2& windowSize);
};