#pragma once
#include <xaudio2.h>

#include <mfapi.h>       // MFStartup, MFCreateMediaType など基本機能
#include <mfidl.h>       // IMFMediaType などのインターフェース定義
#include <mfreadwrite.h> // IMFSourceReader, MFCreateSourceReaderFromURL など

#include <vector>
#include <unordered_map>

#pragma comment(lib, "mfplat.lib")
#pragma comment(lib, "mfreadwrite.lib")
#pragma comment(lib, "mfuuid.lib")

#include "SoundKeys.h"

struct SoundData
{
	WAVEFORMATEX* pWaveFormat = nullptr; // 音の形式（サンプリングレート等）
	std::vector<BYTE> audioBuffer;       //音の波、波形を01でデータ化したもの
};

class GameSound
{
private:
	IXAudio2* _pIXAudio2 { nullptr };
	IXAudio2MasteringVoice* _pMasteringVoice{ nullptr };
	std::unordered_map<SE_Keys, SoundData> _SoundSE_Map{};
	IXAudio2SourceVoice* pSourceVoice{nullptr};
public:
	void Init(IXAudio2& audio, IXAudio2MasteringVoice& master);
	void LoadSoundSE(LPCWSTR path, SE_Keys key);
	void PlaySoundSE(SE_Keys key);
};

