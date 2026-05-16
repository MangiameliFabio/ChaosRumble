#pragma once

#include "Component.h" 

namespace ChaosEngine {
    class GUIComponent : public Component {                                           
    public:
        GUIComponent(GameObject* gameObject);
        virtual ~GUIComponent();

        virtual void onGui();

        static std::vector<GUIComponent*> guiComponentList;
    };
}

