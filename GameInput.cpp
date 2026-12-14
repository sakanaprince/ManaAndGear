#include "GameInput.h"
#include <algorithm>


bool GameInput::GetKey(char keyCode)
{
	//！？！？char型でintの代わりになるんか
	return GetAsyncKeyState(keyCode) & 0x8000;
}

void GameInput::MouseUpdate(int mouseX, int mouseY, bool isMouseLeftClick)
{
	_mouseX = mouseX;
	_mouseY = mouseY;
	_mouseLeftClick = isMouseLeftClick;

	_mouseLeftClickDown = _mouseLeftClick && !_mouseLeftPrevClick;

	_mouseLeftPrevClick = _mouseLeftClick;
}
