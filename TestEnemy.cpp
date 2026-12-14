#include "TestEnemy.h"
#include "GameInput.h"

GameObject* TestEnemy::Clone(Transform initTransform)
{
	return nullptr;
}

void TestEnemy::Update()
{
	hitBox = { transform.position,{transform.position.x + 200,transform.position.y + 150} };

	DrawHitBox();

	if (IsMouseInHitBox() && _pGameInput->GetMouseLeftClickDown())
	{
		transform.position.x += 30;
	}
}

void TestEnemy::OnCloneDelated()
{
}
