#include "GameSound.h"
#include "Utility.h"

void GameSound::Init(IXAudio2& audio, IXAudio2MasteringVoice& master)
{
	_pIXAudio2 = &audio;
	_pMasteringVoice = &master;

    static SoundData testPlaySound{};

    // 1. ファイルからリーダーを作る
    IMFSourceReader* pReader = nullptr;
    HRESULT createSorceReaderFromURLResult = MFCreateSourceReaderFromURL(L"./Data/Sound/shot.mp3", nullptr, &pReader);
    if (Util::IsNG(createSorceReaderFromURLResult)) { Util::FatalError(L"createSorceReaderFromURLResult作成失敗"); }


    // 2. 出力形式を「生のPCMデータ」に指定する
    IMFMediaType* pPartialType = nullptr;
    MFCreateMediaType(&pPartialType);
    pPartialType->SetGUID(MF_MT_MAJOR_TYPE, MFMediaType_Audio);
    pPartialType->SetGUID(MF_MT_SUBTYPE, MFAudioFormat_PCM);
    pReader->SetCurrentMediaType((DWORD)MF_SOURCE_READER_FIRST_AUDIO_STREAM, nullptr, pPartialType);

    // 3. 確定した形式から WAVEFORMATEX を取り出す
    IMFMediaType* pUncompressedType = nullptr;
    pReader->GetCurrentMediaType((DWORD)MF_SOURCE_READER_FIRST_AUDIO_STREAM, &pUncompressedType);
    UINT32 formatSize = 0;
    MFCreateWaveFormatExFromMFMediaType(pUncompressedType, &testPlaySound.pWaveFormat, &formatSize);

    // 4. ループで波形データを吸い出して audioBuffer に追加していく
    while (true) 
    {
        DWORD flags = 0;
        IMFSample* pSample = nullptr;
        pReader->ReadSample((DWORD)MF_SOURCE_READER_FIRST_AUDIO_STREAM, 0, nullptr, &flags, nullptr, &pSample);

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

    pReader->Release();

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
