#pragma once
#include <d2d1.h>
#include <windows.h>
#include <unordered_map>
#include "ArtKeys.h"
#include "Transform.h"

#include <vector>

class IWICImagingFactory;

/// <summary>
/// ここでspriteSeatKeyのn番目のコマを取得って出来たら最高
/// </summary>
struct SpriteSeat
{
	SpriteSheetKeys spriteSeatKey;
	std::vector<ID2D1Bitmap*> spritsVector;
};


class BitmapArt
{
private:
	ID2D1RenderTarget* _pRenderTarget {nullptr};
	IWICImagingFactory* _pWICImagingFactory{ nullptr };
	std::unordered_map<ArtKeys, ID2D1Bitmap*> _pArtMapEnumType;
	std::unordered_map<SpriteSheetKeys, SpriteSeat> _SpriteSeatMapEnumType;

public:
	~BitmapArt() { AllArtRelease(); }

	void Init(ID2D1RenderTarget* renderTargetPointer, IWICImagingFactory* WICImagingFactoryPointer);

	void LoadArt(ArtKeys artKey, LPCWSTR path);

	/// <summary>
	/// スプライトシートから範囲を指定して一枚の絵として使う
	/// </summary>
	/// <param name="artKey"></param>
	/// <param name="path">ファイルのパス　例=> ./Data/art.png</param>
	/// <param name="x">その画像の左上からいくつ右を始点にする</param>
	/// <param name="y">その画像の左上からいくつ下を始点にする</param>
	/// <param name="width">始点から右側いくらを取る</param>
	/// <param name="height">始点から下側いくらを取る</param>
	void LoadSingleArtFromSpriteSheet(ArtKeys artKey, LPCWSTR path, int x, int y, int width, int height);

	void LoadSpriteSheet(SpriteSheetKeys seatKey, LPCWSTR path, int frameCountX, int frameCountY,
		int startX, int startY, int width, int height);

	void DrawArt(ArtKeys key, D2D1_POINT_2F _pos);

	void DrawArtSlice(ArtKeys key, D2D1_POINT_2F _pos, float x, float y);

	void DrawSpriteSeat(SpriteSheetKeys key, int idx, D2D1_POINT_2F _pos);

	void DrawBoxBrush(const Transform::Position& leftTop, const Transform::Position& rightBottom, D2D1_COLOR_F cl = {1.0f, 0.0f, 0.0f, 1.0f})const;

	D2D1_SIZE_F GetArtSize(ArtKeys artkey);

	int GetSpriteSeatVectorSize(SpriteSheetKeys key)
	{
		return _SpriteSeatMapEnumType[key].spritsVector.size();
	}

	void ArtRelease(ArtKeys key, bool messageDisp = false);
	void SpriteSheetRelease(SpriteSheetKeys key, bool messageDisp = false);

	void AllArtRelease();
};

