#include "GUIComponent.h"

namespace ChaosEngine {

	class DebugDisplay : public GUIComponent {
	public:
		explicit DebugDisplay(GameObject* gameObject);

		void initialize(picojson::value& serializedData) override;

		void onGui() override;

	private:
		void debugInfo(float deltaTime);
	};
}