#pragma once
#include <windows.h>
#include <array>
#include "Transform.h"

class GameInput
{
private:
	int _mouseX{ 0 };
	int _mouseY{ 0 };

public:

	/// <summary>
	/// キーが押されているかを確認する
	/// </summary>
	/// <param name="keyCode"> 'Z'みたいに送る。シングルクオーテーションで囲って...（数字の7とシフト）</param>
	/// <returns>そのkeyCodeが押されているならtrueになり、押されていなければfalseになる</returns>
	bool GetKey(char keyCode);

	bool GetMouseClick()
	{

	}

	Transform::Position GetMousePosition() 
	{ 
		return { static_cast<float>(_mouseX), static_cast<float>(_mouseY) }; 
	}
	

	void MouseUpdate(int mouseX, int mouseY);
};

