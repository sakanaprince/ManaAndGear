#include "GameSound.h"
#include "Utility.h"

void GameSound::Init(IXAudio2& audio, IXAudio2MasteringVoice& master)
{







	_pIXAudio2 = &audio;
	_pMasteringVoice = &master;
    //staticが無いと音が壊れる！だから絶対"static"は消しちゃダメだよ
    SoundData testPlaySound{};

    // リーダーを作る(まぁ画像デコードの時みたいなもんだと思えば...)
    IMFSourceReader* pSourceReader = nullptr;
    HRESULT createSorceReaderFromURLResult = MFCreateSourceReaderFromURL(L"./Data/Sound/shot.mp3", nullptr, &pSourceReader);
    if (Util::IsNG(createSorceReaderFromURLResult)) { Util::FatalError(L"createSorceReaderFromURLResult作成失敗"); }


    //全部に毎回 HRESULTは～ってするとキリがない！！だからCreateとか初期化とか大事そうな部分にだけしよう
     
    //メディア形式を意味する変数
    IMFMediaType* pPartialType = nullptr;
    MFCreateMediaType(&pPartialType);
    //これは「音」のメディアで...
    pPartialType->SetGUID(MF_MT_MAJOR_TYPE, MFMediaType_Audio);
    //...非圧縮 PCM オーディオのメディアです。
    pPartialType->SetGUID(MF_MT_SUBTYPE, MFAudioFormat_PCM);
    //ソースリーダーにメディア形式を教える
    pSourceReader->SetCurrentMediaType((DWORD)MF_SOURCE_READER_FIRST_AUDIO_STREAM, nullptr, pPartialType);

    //WaveFormatEX(音のスペック。ステレオとかモノラルとか、再生速度とか) を取り出す
    IMFMediaType* pUncompressedType = nullptr;

    //これGetとか言ってるけど、戻り値はHRESULTです。
    //しかもやってることは第三引数にメディアタイプをセットしてるぽい...どういう事ですか
    pSourceReader->GetCurrentMediaType((DWORD)MF_SOURCE_READER_FIRST_AUDIO_STREAM, &pUncompressedType);
    UINT32 formatSize = 0;
    MFCreateWaveFormatExFromMFMediaType(pUncompressedType, &testPlaySound.pWaveFormat, &formatSize);


    // 4. ループで波形データを吸い出して audioBuffer に追加していく
    while (true) 
    {
        DWORD flags = 0;
        IMFSample* pSample = nullptr;
        pSourceReader->ReadSample((DWORD)MF_SOURCE_READER_FIRST_AUDIO_STREAM, 0, nullptr, &flags, nullptr, &pSample);

        if (flags & MF_SOURCE_READERF_ENDOFSTREAM) { break; }
        if (pSample == nullptr) { continue; }

        // サンプルからバッファを取り出してロック（中身を覗ける状態にする）
        IMFMediaBuffer* pBuffer = nullptr;
        pSample->ConvertToContiguousBuffer(&pBuffer);

        BYTE* pAudioData = nullptr;
        DWORD currentLength = 0;
        pBuffer->Lock(&pAudioData, nullptr, &currentLength);

        // 取り出したバイト列を vector の末尾に連結する
        testPlaySound.audioBuffer.insert(
            testPlaySound.audioBuffer.end(),
            pAudioData,
            pAudioData + currentLength
        );

        // ロック解除と一時オブジェクトの解放
        pBuffer->Unlock();
        pBuffer->Release();
        pSample->Release();
    }

    pSourceReader->Release();

    // 5. 再生プレイヤー（ソースボイス）を作成
    IXAudio2SourceVoice* pSourceVoice = nullptr;
    HRESULT hr = _pIXAudio2->CreateSourceVoice(&pSourceVoice, testPlaySound.pWaveFormat);
    if (Util::IsNG(hr)) { Util::FatalError(L"ソースボイス作成失敗"); }

    // 6. 波形データをプレイヤーにセット
    XAUDIO2_BUFFER buffer = { 0 };
    buffer.AudioBytes = (UINT32)testPlaySound.audioBuffer.size();
    buffer.pAudioData = testPlaySound.audioBuffer.data();
    buffer.Flags = XAUDIO2_END_OF_STREAM;

    pSourceVoice->SubmitSourceBuffer(&buffer);

    // 7. 再生スタート！
    pSourceVoice->Start(0);
}
