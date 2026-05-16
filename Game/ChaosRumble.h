#pragma once
#include "HitFeedback.h"

class ChaosRumble {
private:
	static ChaosRumble* _instance;

public:
	ChaosRumble();
	~ChaosRumble() = default;

	static ChaosRumble* GetInstance() { return _instance; };

	void InitGame();
	void spawnHitFeedback(HitFeedback::Type feedbackType, const glm::vec2& pos);

	int score = 0.f;
};