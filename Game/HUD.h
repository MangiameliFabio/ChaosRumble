#pragma once

#include "GUIComponent.h"
#include "ChaosEngine.h"

namespace ChaosEngine {

	class HUD : public GUIComponent {
	public:
		explicit HUD(GameObject* gameObject);

		void initialize(picojson::value& serializedData) override;

		void onGui() override;

	private:
		void guiGameInfo();

		int life = 3;
		int score = 42;
	};
}