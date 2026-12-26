#include "ManaAndGear.h"

#include "TestPlayer.h"
#include "TestBullet.h"
#include "TestEnemy.h"

Transform::Position PLAYER_INIT_POS{200,400};

TestPlayer player{200,400};
TestBullet bullet{200,300};
TestEnemy enemy{ 100,100 };

int waitTime = 0;

float speed{ 5.0f };
float dirX{ 0.0f };
float dirY{ 0.0f };

wchar_t text[64];	

World_WakeUp
{
	ManaAndGear::_bitmapArt.LoadSingleArtFromSpriteSheet(ArtKeys::ArtNumber1, L"./Data/Image/test2.png",10,20,64,64);
	ManaAndGear::_bitmapArt.LoadArt(ArtKeys::ArtNumber2, L"./Data/Image/Ammonite.png");
	ManaAndGear::_bitmapArt.LoadArt(ArtKeys::ArtNumber3, L"./Data/Image/test.png");
	ManaAndGear::_bitmapArt.LoadSpriteSheet(SpriteSheetKeys::SpriteSeatNumber1, L"./Data/Image/ghostEnemy.png",3,1,0,0,256,256);

	//リリース処理テスト用
	ManaAndGear::_bitmapArt.LoadArt(ArtKeys::ArtNumber4, L"./Data/Image/test.png");
	ManaAndGear::_bitmapArt.LoadSpriteSheet(SpriteSheetKeys::SpriteSeatNumber2, L"./Data/Image/ghostEnemy.png", 3, 1, 0, 0, 256, 256);

	player.SetArt(ArtKeys::ArtNumber1);
	player.SetSpriteSeat(SpriteSheetKeys::SpriteSeatNumber1);
	player.SetAnimationSpeed(5.0f);
	player.SetAnimationMode(true);
	player._isHitBoxDraw = true;

	bullet.SetArt(ArtKeys::ArtNumber2);
	bullet.SetActive(false);
	bullet._isHitBoxDraw = true;

	enemy.SetArt(ArtKeys::ArtNumber2);

	//文字列の準備
	swprintf(text, 64, L"やぁ！123キーを押してみてください");
	_gameSound.LoadSoundSE(L"./Data/Sound/shot.mp3", SE_Keys::SE_0);

}

World_Start{}

World_FirstUpdate
{
	if (_gameInput.GetKey('A')) { dirX = -1.0f; }
	else if(_gameInput.GetKey('D')) { dirX = 1.0f;}
	else { dirX = 0.0f; }

	if (_gameInput.GetKey('W')) { dirY = -1.0f; }
	else if (_gameInput.GetKey('S')) { dirY = 1.0f; }	
	else { dirY = 0.0f; }

	player.transform.position += {dirX * speed, dirY * speed};
	player.transform.position = ManaAndGear::_gameInput.GetMousePosition();
	player._isHitBoxDraw = true;

	player.hitBox.leftTopPosition = player.transform.position;
	player.hitBox.rightBottomPosition = player.transform.position + Transform::Position{256,256};

	player.AnimationUpdate(deltaTime);

	if (_gameInput.GetKey('Q'))
	{
		player.animSpeed += deltaTime;
	}
	else if (_gameInput.GetKey('E'))
	{
		player.animSpeed -= deltaTime;
	}

	player.SetAnimationSpeed(player.animSpeed);



	if (_gameInput.GetMouseLeftClick())
	{
		_gameSound.PlaySoundSE(SE_Keys::SE_0);
	}

	if (_gameInput.GetMouseLeftClickDown())
	{
		GameObject* ob = bullet.Clone(player.transform);
		ob->SetArt(ArtKeys::ArtNumber2);
		ob->SetActive(true);
	}

	_bitmapArt.DrawArt(ArtKeys::ArtNumber3, { 30,50 });

	//画像リリーステスト用
	if (_gameInput.GetKey('R'))
	{
		_bitmapArt.ArtRelease(ArtKeys::ArtNumber4, true);
	}

	if (_gameInput.GetKey('T'))
	{
		_bitmapArt.SpriteSheetRelease(SpriteSheetKeys::SpriteSeatNumber2, true);
	}
}

float timer{ 0.0f };
UINT32 typewriterCount{ 0 };
World_SecondUpdate
{
	if (_gameInput.GetKey('1')) { ManaAndGear::UI::fontText.TextDraw(30, 30,text, D2D1_COLOR_F{ 1,1,1,1 }); }
	else if (_gameInput.GetKey('2')) { ManaAndGear::UI::fontText.TextDraw(30, 30, text, D2D1_COLOR_F{ 0,1,0,1 }); }
	else if (_gameInput.GetKey('3')) { ManaAndGear::UI::fontText.TextDraw(30, 30, text); }
	else { ManaAndGear::UI::fontText.TextDraw(30, 30, text, D2D1_COLOR_F{0,0,0,1}); }
	
	std::wstring message = L"NowTime: " + std::to_wstring(ManaAndGear::_time.GetNowTime());

	ManaAndGear::UI::fontText.TextDraw(10,0, message.c_str());

	timer += deltaTime;
	if (timer > 0.032f)
	{
		typewriterCount++;
		timer = 0.0f;
	}	

	ManaAndGear::UI::fontText.TextDrawTypewriter(60,100,
		L"これはサンプルです。WASDキーでキャラを移動させられます。\n"
		L"QEキーでアニメーション速度を変更できます。\nスペースキーで弾が打てます。\nRTキーで内部で読み込んでいる画像を解放できます。\n（使用していないのでクラッシュしません）"
		L"",D2D1_COLOR_F{0,0,0,1},typewriterCount);
}

World_End
{
	ManaAndGear::_bitmapArt.ArtRelease(ArtKeys::ArtNumber1);
	ManaAndGear::_bitmapArt.ArtRelease(ArtKeys::ArtNumber2);
	ManaAndGear::_bitmapArt.ArtRelease(ArtKeys::ArtNumber3);
	ManaAndGear::_bitmapArt.SpriteSheetRelease(SpriteSheetKeys::SpriteSeatNumber1);
}