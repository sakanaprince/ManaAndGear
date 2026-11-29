#include "ManaAndGear.h"

#include "TestPlayer.h"
#include "TestBullet.h"
#include "TestEnemy.h"

Transform::Position PLAYER_INIT_POS{200,400};

TestPlayer player{200,400};
TestBullet bullet{200,300};
//TestEnemy enemy{ 100,-100 };

int waitTime = 0;

float speed{ 5.0f };
float dirX{ 0.0f };
float dirY{ 0.0f };

wchar_t text[64];	

World_WakeUp
{
	//ManaAndGear::_bitmapArt.LoadArt(ArtKeys::ArtNumber1, L"./Data/Image/test2.png");
	ManaAndGear::_bitmapArt.LoadSingleArtFromSpriteSheet(ArtKeys::ArtNumber1, L"./Data/Image/test2.png",10,20,64,64);
	ManaAndGear::_bitmapArt.LoadArt(ArtKeys::ArtNumber2, L"./Data/Image/Ammonite.png");
	ManaAndGear::_bitmapArt.LoadSpriteSheet(SpriteSheetKeys::SpriteSeatNumber1, L"./Data/Image/ghostEnemy.png",3,1,0,0,256,256);
	ManaAndGear::_bitmapArt.LoadArt(ArtKeys::ArtNumber3, L"./Data/Image/test.png");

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


	swprintf(text, 64, L"やぁ！123キーを押してみてください");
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

	if (_gameInput.GetKey(VK_SPACE))
	{
		GameObject* ob = bullet.Clone(player.transform);
		ob->SetArt(ArtKeys::ArtNumber2);
		ob->SetActive(true);
	}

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

	_bitmapArt.DrawArt(ArtKeys::ArtNumber3, { 30,50 });


	//画像リリーステスト用
	if (_gameInput.GetKey('R'))
	{
		_bitmapArt.ArtRelease(ArtKeys::ArtNumber4);
	}

	if (_gameInput.GetKey('T'))
	{
		_bitmapArt.SpriteSheetRelease(SpriteSheetKeys::SpriteSeatNumber2);
	}
}

float timer{ 0.0f };
UINT32 typewriterCount{ 0 };
World_SecondUpdate
{

	if (_gameInput.GetKey('1')) { ManaAndGear::UI::fontText.TextDraw(30, 30,text, D2D1_COLOR_F{ 1,1,1,1 }); }
	else if (_gameInput.GetKey('2')) { ManaAndGear::UI::fontText.TextDraw(30, 30, text, D2D1_COLOR_F{ 0,1,0,1 }); }
	else if (_gameInput.GetKey('3')) { ManaAndGear::UI::fontText.TextDraw(30, 30, text); }
	else { ManaAndGear::UI::fontText.TextDraw(30, 70, text, D2D1_COLOR_F{0,0,0,1}); }
	
	std::wstring message = L"NowTime: " + std::to_wstring(ManaAndGear::_time.GetNowTime());

	ManaAndGear::UI::fontText.TextDraw(30,100,message.c_str());

	timer += deltaTime;
	if (timer > 0.2f)
	{
		typewriterCount++;
		timer = 0.0f;
	}
		

	ManaAndGear::UI::fontText.TextDrawTypewriter(60,200,
		L"ほにゅうびんってなんですか？そう私はよく聞かれるが\nその答えはあざらしが"
		L"知っていると答える。ではあざらしとは何か？\nそれは私がよく知っていると思う。"
		L"そう、あざらしとはマジックあざらしである。魔法を使って国を救う正義の存在である。",D2D1_COLOR_F{1,0,0,1},typewriterCount);
}