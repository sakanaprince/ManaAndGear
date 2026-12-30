#include "GameSound.h"
#include "Utility.h"

void GameSound::Init(IXAudio2& audio, IXAudio2MasteringVoice& master)
{
    //オーディオ機能が使えるようにポインタを設定する
	_pIXAudio2 = &audio;
	_pMasteringVoice = &master;
}

void GameSound::LoadSoundSE(LPCWSTR path, SE_Keys key)
{
    // リーダーを作る(まぁ画像デコードの時みたいなもんだと思えば...)
    ComPtr<IMFSourceReader> pSourceReader = nullptr;
    HRESULT createSorceReaderFromURLResult = MFCreateSourceReaderFromURL(path, nullptr, &pSourceReader);
    if (Util::IsNG(createSorceReaderFromURLResult)) { Util::FatalError(L"createSorceReaderFromURLResult作成失敗"); }


    //全部に毎回 HRESULTは～ってするとキリがない！！だからCreateとか初期化とか大事そうな部分にだけしよう
     
    //メディア形式を意味する変数の宣言とクリエイトしとく
    ComPtr<IMFMediaType> pPartialType = nullptr;
    MFCreateMediaType(&pPartialType);

    //これは「音」のメディアで...
    pPartialType->SetGUID(MF_MT_MAJOR_TYPE, MFMediaType_Audio);
    //...非圧縮 PCM オーディオのメディアです。
    pPartialType->SetGUID(MF_MT_SUBTYPE, MFAudioFormat_PCM);


    //ソースリーダーにメディア形式(直前の上2行で作成した)を教える
    pSourceReader->SetCurrentMediaType((DWORD)MF_SOURCE_READER_FIRST_AUDIO_STREAM, nullptr, pPartialType.Get());

    //WaveFormatEX(音のスペック。ステレオとかモノラルとか、再生速度とか) を取り出す
    ComPtr<IMFMediaType> pUncompressedType = nullptr;

    //これGetとか言ってるけど、戻り値はHRESULTです。
    //しかもやってることは第2引数にメディアタイプをセットしてるぽい...どういう事ですか
    //第2引数がメディアタイプをゲットできるってこと？
    pSourceReader->GetCurrentMediaType((DWORD)MF_SOURCE_READER_FIRST_AUDIO_STREAM, &pUncompressedType);

    UINT32 formatSize = 0;

    //メディアファンデーション
    MFCreateWaveFormatExFromMFMediaType(pUncompressedType.Get(), &_SoundSE_Map[key].pWaveFormat, &formatSize);

    // 4. ループで波形データを吸い出して audioBuffer に追加していく
    while (true) 
    {
        DWORD flags = 0;
        ComPtr<IMFSample> pSample = nullptr;
        pSourceReader->ReadSample((DWORD)MF_SOURCE_READER_FIRST_AUDIO_STREAM, 0, nullptr, &flags, nullptr, &pSample);

        if (flags & MF_SOURCE_READERF_ENDOFSTREAM) { break; }
        if (pSample == nullptr) { continue; }

        // サンプルからバッファを取り出してロック（中身を覗ける状態にする）
        ComPtr<IMFMediaBuffer> pBuffer = nullptr;
 
        HRESULT bufferConvResult = pSample->ConvertToContiguousBuffer(&pBuffer);
        if (Util::IsNG(bufferConvResult)) { Util::FatalError(L"コンバート失敗 GameSound"); }

        BYTE* pAudioData = nullptr;
        DWORD currentLength = 0;
        pBuffer->Lock(&pAudioData, nullptr, &currentLength);

        // 取り出したバイト列を vector の末尾に連結する
        _SoundSE_Map[key].audioBuffer.insert(
            _SoundSE_Map[key].audioBuffer.end(),
            pAudioData,
            pAudioData + currentLength
        );

        // ロック解除と一時オブジェクトの解放
        pBuffer->Unlock();
    }
}

void GameSound::PlaySoundSE(SE_Keys key)
{
    auto it = _SoundSE_Map.find(key);
    if (it == _SoundSE_Map.end())
    {
        return; 
    }

    //ソースボイスポインタを作成して音の再生を開始
    IXAudio2SourceVoice* pSourceVoiceTemp{nullptr};
    HRESULT hr = _pIXAudio2->CreateSourceVoice(&pSourceVoiceTemp, it->second.pWaveFormat);
    if (Util::IsNG(hr)) { Util::FatalError(L"ソースボイス作成失敗"); }

    // 波形データをプレイヤーにセット
    XAUDIO2_BUFFER buffer = { 0 };
    buffer.AudioBytes = (UINT32)it->second.audioBuffer.size();
    buffer.pAudioData = it->second.audioBuffer.data();
    buffer.Flags = XAUDIO2_END_OF_STREAM;

    pSourceVoiceTemp->SubmitSourceBuffer(&buffer);

    pSourceVoiceTemp->Start();

    _activeAudioSourceVoices.push_back(pSourceVoiceTemp);
}

void GameSound::Update()
{
    for (auto it = _activeAudioSourceVoices.begin(); it !=_activeAudioSourceVoices.end();)
    {
        auto buff = *it;

        if (buff == nullptr)
        { 
            ++it;
            continue;
        }

        XAUDIO2_VOICE_STATE state{};
        buff->GetState(&state);

        //音を鳴らし終えたAudioSourceはキューの要素数が0になるので音を鳴らし終えたと判断できる
        //再生中の音も1つの要素としてカウントされる
        if (state.BuffersQueued == 0)
        {
            buff->Stop();
            buff->FlushSourceBuffers();
            buff->DestroyVoice();

            //erase後の位置を受けるのを忘れず
            it = _activeAudioSourceVoices.erase(it);
        }
        else
        {
            ++it;
        }
    }
}

void GameSound::ReleaseSoundSE(SE_Keys key)
{
    auto it = _SoundSE_Map.find(key);

    if (it == _SoundSE_Map.end() || _SoundSE_Map.empty())
    {
        return;
    }

    if (it->second.pWaveFormat != nullptr)
    {
        CoTaskMemFree(it->second.pWaveFormat);
        it->second.pWaveFormat = nullptr;
    }

    // map から消すと、audioBuffer のメモリも自動で解放される
    _SoundSE_Map.erase(it);
}
