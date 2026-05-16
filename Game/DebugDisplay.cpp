#include "DebugDisplay.h"
#include "ChaosEngine.h"

namespace ChaosEngine {

	DebugDisplay::DebugDisplay(GameObject* gameObject) : GUIComponent(gameObject) {
	}

	void DebugDisplay::initialize(picojson::value& serializedData) {
		Component::initialize(serializedData);
	}

	void DebugDisplay::debugInfo(float deltaTime) {
		auto winsize = CHAOSENGINE->GetScreenSize();
		ImVec2 size = { 400, 220 };
		ImVec2 pos = { 0, 0};
		auto cond = ImGuiCond_Always;
		ImVec2 pivot = { 0, 0 };
		ImGui::SetNextWindowPos(pos, cond, pivot);

		//std::cout << "x: " << size.x << "y: " << size.y << std::endl;

		ImGui::SetNextWindowSize(size, cond);
		auto flags =
			ImGuiWindowFlags_NoTitleBar |
			ImGuiWindowFlags_NoResize |
			ImGuiWindowFlags_NoMove |
			ImGuiWindowFlags_NoScrollbar;
		bool* open = nullptr;
		ImGui::Begin("#debuginfo", open, flags);
		ImGui::PushFont(Engine::GetInstance()->baseFont);

		ImVec2 window_min = ImGui::GetWindowContentRegionMin();
		ImVec2 window_max = ImGui::GetWindowContentRegionMax();
		float windowWidth = window_max.x - window_min.x;

		auto fps = std::to_string(1 / CHAOSENGINE->dTime);
		auto frame = std::to_string(CHAOSENGINE->GetFrame());
		auto timeElapsed = std::to_string( 1000 * CHAOSENGINE->dTime);
		// auto timeComputation = std::to_string(CHAOSENGINE->GetTimeComputationMs());

		float width;

		ImGui::Text("FPS:"); ImGui::SameLine();
		width = ImGui::CalcTextSize(fps.c_str()).x;
		ImGui::SetCursorPosX(windowWidth - width);
		ImGui::Text(fps.c_str());

		ImGui::Text("Frame:"); ImGui::SameLine();
		width = ImGui::CalcTextSize(frame.c_str()).x;
		ImGui::SetCursorPosX(windowWidth - width);
		ImGui::Text(frame.c_str());

		ImGui::Text("Time Elapsed:"); ImGui::SameLine();
		width = ImGui::CalcTextSize(timeElapsed.c_str()).x;
		ImGui::SetCursorPosX(windowWidth - width);
		ImGui::Text(timeElapsed.c_str());

		/*ImGui::Text("Time Computation:"); ImGui::SameLine();
		width = ImGui::CalcTextSize(timeComputation.c_str()).x;
		ImGui::SetCursorPosX(windowWidth - width);
		ImGui::Text(timeComputation.c_str());*/

		ImGui::PopFont();
		ImGui::End();
	}

	void DebugDisplay::onGui() {
		debugInfo(CHAOSENGINE->dTime);
	}
}