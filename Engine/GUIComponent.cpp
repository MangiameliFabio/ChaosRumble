#include "GUIComponent.h";

namespace ChaosEngine{
	std::vector<GUIComponent*> GUIComponent::guiComponentList;

	GUIComponent::GUIComponent(GameObject* gameObject) : Component(gameObject)
	{
		guiComponentList.push_back(this);
	}

	GUIComponent::~GUIComponent()
	{
		auto it = std::find(guiComponentList.begin(), guiComponentList.end(), this);

		if (it != guiComponentList.end()) {
			guiComponentList.erase(it);
		}
	}

	void GUIComponent::onGui()
	{
	}
}

