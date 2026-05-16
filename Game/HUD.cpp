#include "HUD.h"
#include "sre/SDLRenderer.hpp"
#include "ChaosEngine.h"
#include "MovementComponent.h"
#include "ChaosRumble.h"

namespace ChaosEngine {
	HUD::HUD(GameObject* gameObject) : GUIComponent(gameObject) {
	}

	void HUD::initialize(picojson::value& serializedData) {
		Component::initialize(serializedData);
	}

	void HUD::guiGameInfo() {
		GameObject* player = Engine::GetInstance()->findGameObjectByName("Player");
		if (player == nullptr) return;

		auto movementComponent = player->getComponent<MovementComponent>();
		
		//std::cout << "something" << std::endl;
		auto winsize = CHAOSENGINE->GetScreenSize();
		ImVec2 size = { 220, 110 };
		ImVec2 pos = { winsize.x - size.x, 0 };
		auto cond = ImGuiCond_Always;
		ImVec2 pivot = { 0,0 };
		ImGui::SetNextWindowPos(pos, cond, pivot);

		ImGui::SetNextWindowSize(size, cond);
		auto flags =
			ImGuiWindowFlags_NoTitleBar |
			ImGuiWindowFlags_NoResize |
			ImGuiWindowFlags_NoMove |
			ImGuiWindowFlags_NoScrollbar;
		bool* open = nullptr;
		ImGui::Begin("#gameinfo", open, flags);
		ImGui::PushFont(Engine::GetInstance()->baseFont);

		ImVec2 window_min = ImGui::GetWindowContentRegionMin();
		ImVec2 window_max = ImGui::GetWindowContentRegionMax();
		float windowWidth = window_max.x - window_min.x;

		auto lifeStr = std::to_string(movementComponent->getHealth());
		auto scoreStr = std::to_string(ChaosRumble::GetInstance()->score);
		float width;

		// draw life
		ImGui::Text("Life:"); ImGui::SameLine();
		width = ImGui::CalcTextSize(lifeStr.c_str()).x;
		ImGui::SetCursorPosX(windowWidth - width);
		ImGui::Text(lifeStr.c_str());

		// draw score
		ImGui::PushID(1);
		ImGui::Text("Score:"); ImGui::SameLine();
		width = ImGui::CalcTextSize(scoreStr.c_str()).x;
		ImGui::SetCursorPosX(windowWidth - width); // align right
		ImGui::Text(scoreStr.c_str());
		ImGui::PopID();

		// draw background
		// background for the GUI

		ImGui::PopFont();
		ImGui::End();
	}

	void HUD::onGui() {
		// std::cout << "I am being ran" << std::endl;
		guiGameInfo();
	}
}