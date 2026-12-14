#pragma once
#include <windows.h>
#include <array>
#include "Transform.h"

//GameObjectがマウス座標を使いたいのでクラス外で宣言している



class GameInput
{
private:
	bool _mouseLeftClick{ false };
	bool _mouseLeftClickDown{ false };
	bool _mouseLeftPrevClick{ false };
	int _mouseX{ 0 };
	int _mouseY{ 0 };
public:



	/// <summary>
	/// キーが押されているかを確認する
	/// </summary>
	/// <param name="keyCode"> 'Z'みたいに送る。シングルクオーテーションで囲って...（数字の7とシフト）</param>
	/// <returns>そのkeyCodeが押されているならtrueになり、押されていなければfalseになる</returns>
	bool GetKey(char keyCode);

	/// <summary>
/// マウスの左ボタンが押されているならtrue
/// </summary>
	bool GetMouseLeftClick() const
	{
		return _mouseLeftClick;
	}
	
	/// <summary>
	/// マウスの左ボタンが押された瞬間ならtrue
	/// </summary>
	bool GetMouseLeftClickDown() const
	{
		return _mouseLeftClickDown;
	}

	/// <summary>
	/// マウスカーソルの現在位置が分かる
	/// </summary>
	/// <returns></returns>
	Transform::Position GetMousePosition() 
	{ 
		return { static_cast<float>(_mouseX), static_cast<float>(_mouseY) }; 
	}
	

	void MouseUpdate(int mouseX, int mouseY, bool isMouseLeftClick);
};

