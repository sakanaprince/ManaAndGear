#pragma once
#include "GameObjcet.h"

class TestEnemy : public GameObject
{
public:
	TestEnemy(float _x, float _y) :GameObject(_x, _y) {}

	// GameObject ‚ğ‰î‚µ‚ÄŒp³‚³‚ê‚Ü‚µ‚½
	GameObject* Clone(Transform initTransform) override;
	void Update() override;
	void OnCloneDelated() override;
};

