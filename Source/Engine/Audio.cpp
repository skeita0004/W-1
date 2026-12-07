#include <Windows.h>
#include <xaudio2.h>
#include <mfapi.h>
#include <mfobjects.h>
#include <mfidl.h>
#include <mfreadwrite.h>
#include <wrl/client.h>
#include <algorithm>
#include <cctype>
#include <cstring>
#include <limits>
#include <string>
#include <utility>
#include <vector>
#include "Audio.hpp"

using Microsoft::WRL::ComPtr;

//サウンドを管理する（XAudio使用）
namespace
{
	//ファイルごとに必要な情報
	struct AudioData
	{
		//サウンド情報
		XAUDIO2_BUFFER buffer{};
		//再生データを保持
		std::vector<BYTE> audioBytes;
		//同時再生用のSourceVoice
		std::vector<IXAudio2SourceVoice*> sourceVoices;
		//ファイル名
		std::string fileName;
	};

	//XAudio本体
	IXAudio2* pXAudio = nullptr;
	//マスターボイス
	IXAudio2MasteringVoice* pMasteringVoice = nullptr;
	std::vector<AudioData> audioDatas;
	bool comInitialized = false;
	bool mediaFoundationInitialized = false;

	//UTF-8のファイル名をWindows形式へ変換
	std::wstring ToWideString(const std::string& value)
	{
		if (value.empty())
			return {};

		int length = MultiByteToWideChar(
			CP_UTF8, MB_ERR_INVALID_CHARS, value.c_str(), -1, nullptr, 0);
		UINT codePage = CP_UTF8;

		if (length == 0)
		{
			codePage = CP_ACP;
			length = MultiByteToWideChar(
				codePage, 0, value.c_str(), -1, nullptr, 0);
		}

		if (length == 0)
			return {};

		std::wstring result(static_cast<size_t>(length), L'\0');
		if (MultiByteToWideChar(
			codePage, 0, value.c_str(), -1, result.data(), length) == 0)
		{
			return {};
		}

		result.pop_back();
		return result;
	}

	//Media Foundation用に絶対パスへ変換
	std::wstring ToAbsoluteWidePath(const std::string& value)
	{
		const std::wstring path = ToWideString(value);
		if (path.empty())
			return {};

		const DWORD required = GetFullPathNameW(path.c_str(), 0, nullptr, nullptr);
		if (required == 0)
			return {};

		std::wstring absolutePath(static_cast<size_t>(required), L'\0');
		const DWORD length = GetFullPathNameW(
			path.c_str(), required, absolutePath.data(), nullptr);
		if (length == 0 || length >= required)
			return {};

		absolutePath.resize(length);
		return absolutePath;
	}

	//WAVファイルのフォーマットと波形データを読み込む
	bool LoadWaveFile(
		const std::string& fileName,
		std::vector<BYTE>& formatBytes,
		std::vector<BYTE>& audioBytes)
	{
		const std::wstring wideFileName = ToAbsoluteWidePath(fileName);
		if (wideFileName.empty())
			return false;

		//ファイルを開く
		HANDLE file = CreateFileW(
			wideFileName.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr,
			OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
		if (file == INVALID_HANDLE_VALUE)
			return false;

		LARGE_INTEGER fileSize{};
		if (!GetFileSizeEx(file, &fileSize) || fileSize.QuadPart < 12 ||
			fileSize.QuadPart > (std::numeric_limits<DWORD>::max)())
		{
			CloseHandle(file);
			return false;
		}

		std::vector<BYTE> fileBytes(static_cast<size_t>(fileSize.QuadPart));
		DWORD bytesRead = 0;
		const BOOL readSucceeded = ReadFile(
			file, fileBytes.data(), static_cast<DWORD>(fileBytes.size()),
			&bytesRead, nullptr);
		CloseHandle(file);

		if (!readSucceeded || bytesRead != fileBytes.size() ||
			std::memcmp(fileBytes.data(), "RIFF", 4) != 0 ||
			std::memcmp(fileBytes.data() + 8, "WAVE", 4) != 0)
		{
			return false;
		}

		//チャンクごとのフォーマット情報と波形データを読み取る
		//fmtチャンクとdataチャンクを探す
		bool foundFormat = false;
		bool foundAudio = false;
		size_t offset = 12;

		while (offset + 8 <= fileBytes.size())
		{
			//次のチャンクIDとサイズを取得
			const BYTE* chunkHeader = fileBytes.data() + offset;
			DWORD chunkSize = 0;
			std::memcpy(&chunkSize, chunkHeader + 4, sizeof(chunkSize));
			offset += 8;

			if (chunkSize > fileBytes.size() - offset)
				return false;

			if (std::memcmp(chunkHeader, "fmt ", 4) == 0)
			{
				//フォーマットを読み取る
				//https://learn.microsoft.com/ja-jp/windows/win32/api/mmeapi/ns-mmeapi-waveformatex
				//形式、チャンネル数、サンプリング数などを保存
				if (chunkSize < 16)
					return false;

				formatBytes.assign(
					(std::max)(static_cast<size_t>(chunkSize), sizeof(WAVEFORMATEX)), 0);
				std::memcpy(formatBytes.data(), fileBytes.data() + offset, chunkSize);
				foundFormat = true;
			}
			else if (std::memcmp(chunkHeader, "data", 4) == 0)
			{
				//波形データを保存
				audioBytes.assign(
					fileBytes.begin() + offset,
					fileBytes.begin() + offset + chunkSize);
				foundAudio = true;
			}
			//fmtとdata以外のチャンクは読み飛ばす

			offset += chunkSize;
			if ((chunkSize & 1) != 0 && offset < fileBytes.size())
				++offset;
		}

		return foundFormat && foundAudio && !audioBytes.empty();
	}

	//Media FoundationでMP3をPCMへでこーど
	bool DecodeMp3File(
		const std::string& fileName,
		std::vector<BYTE>& formatBytes,
		std::vector<BYTE>& audioBytes)
	{
		if (!mediaFoundationInitialized)
			return false;

		const std::wstring wideFileName = ToAbsoluteWidePath(fileName);
		if (wideFileName.empty())
			return false;

		ComPtr<IMFSourceReader> reader;
		HRESULT hr = MFCreateSourceReaderFromURL(
			wideFileName.c_str(), nullptr, reader.GetAddressOf());
		if (FAILED(hr))
			return false;

		//音声ストリームだけを選ぶ
		hr = reader->SetStreamSelection(MF_SOURCE_READER_ALL_STREAMS, FALSE);
		if (FAILED(hr))
			return false;

		hr = reader->SetStreamSelection(MF_SOURCE_READER_FIRST_AUDIO_STREAM, TRUE);
		if (FAILED(hr))
			return false;

		ComPtr<IMFMediaType> outputType;
		hr = MFCreateMediaType(outputType.GetAddressOf());
		if (FAILED(hr))
			return false;

		//XAudio2で再生できる16-bit PCMを指定
		hr = outputType->SetGUID(MF_MT_MAJOR_TYPE, MFMediaType_Audio);
		if (FAILED(hr))	return false;
		hr = outputType->SetGUID(MF_MT_SUBTYPE, MFAudioFormat_PCM);
		if (FAILED(hr))	return false;
		hr = outputType->SetUINT32(MF_MT_AUDIO_BITS_PER_SAMPLE, 16);
		if (FAILED(hr))	return false;

		hr = reader->SetCurrentMediaType(
			MF_SOURCE_READER_FIRST_AUDIO_STREAM, nullptr, outputType.Get());
		if (FAILED(hr))
			return false;

		ComPtr<IMFMediaType> currentType;
		hr = reader->GetCurrentMediaType(
			MF_SOURCE_READER_FIRST_AUDIO_STREAM, currentType.GetAddressOf());
		if (FAILED(hr))
			return false;

		//出力形式をXAudio2用のWAVEFORMATEXへ変換
		WAVEFORMATEX* waveFormat = nullptr;
		UINT32 waveFormatSize = 0;
		hr = MFCreateWaveFormatExFromMFMediaType(
			currentType.Get(), &waveFormat, &waveFormatSize,
			MFWaveFormatExConvertFlag_Normal);
		if (FAILED(hr))
			return false;

		formatBytes.assign(
			reinterpret_cast<BYTE*>(waveFormat),
			reinterpret_cast<BYTE*>(waveFormat) + waveFormatSize);
		CoTaskMemFree(waveFormat);

		//デコード済みサンプルを連結
		for (;;)
		{
			DWORD actualStream = 0;
			DWORD flags = 0;
			LONGLONG timestamp = 0;
			ComPtr<IMFSample> sample;

			hr = reader->ReadSample(
				MF_SOURCE_READER_FIRST_AUDIO_STREAM, 0, &actualStream,
				&flags, &timestamp, sample.GetAddressOf());
			if (FAILED(hr))
				return false;

			if (sample)
			{
				ComPtr<IMFMediaBuffer> mediaBuffer;
				hr = sample->ConvertToContiguousBuffer(mediaBuffer.GetAddressOf());
				if (FAILED(hr))
					return false;

				BYTE* bufferData = nullptr;
				DWORD currentLength = 0;
				hr = mediaBuffer->Lock(&bufferData, nullptr, &currentLength);
				if (FAILED(hr))
					return false;

				if (currentLength > 0)
				{
					audioBytes.insert(
						audioBytes.end(), bufferData, bufferData + currentLength);
				}
				mediaBuffer->Unlock();
			}

			if ((flags & MF_SOURCE_READERF_ERROR) != 0)
				return false;

			if ((flags & MF_SOURCE_READERF_ENDOFSTREAM) != 0)
				break;
		}

		return !audioBytes.empty();
	}

	int RegisterAudio(
		const std::string& fileName,
		bool isLoop,
		int voiceCount,
		std::vector<BYTE>&& formatBytes,
		std::vector<BYTE>&& audioBytes)
	{
		//同時再生最大数と音声データを確認
		if (!pXAudio || voiceCount <= 0 || audioBytes.empty() ||
			audioBytes.size() > (std::numeric_limits<UINT32>::max)() ||
			formatBytes.size() < sizeof(WAVEFORMATEX))
		{
			return -1;
		}

		AudioData data;
		data.fileName = fileName;
		data.audioBytes = std::move(audioBytes);
		data.buffer.pAudioData = data.audioBytes.data();
		data.buffer.AudioBytes = static_cast<UINT32>(data.audioBytes.size());
		data.buffer.Flags = XAUDIO2_END_OF_STREAM;
		if (isLoop)
		{
			//ループ再生なら無限ループを指定
			data.buffer.LoopCount = XAUDIO2_LOOP_INFINITE;
		}

		const auto* format = reinterpret_cast<const WAVEFORMATEX*>(formatBytes.data());
		data.sourceVoices.reserve(static_cast<size_t>(voiceCount));

		//同時再生数分のSourceVoiceを作成
		for (int i = 0; i < voiceCount; ++i)
		{
			IXAudio2SourceVoice* voice = nullptr;
			const HRESULT hr = pXAudio->CreateSourceVoice(&voice, format);
			if (FAILED(hr))
			{
				for (IXAudio2SourceVoice* createdVoice : data.sourceVoices)
					createdVoice->DestroyVoice();
				return -1;
			}
			data.sourceVoices.push_back(voice);
		}

		audioDatas.push_back(std::move(data));
		return static_cast<int>(audioDatas.size()) - 1;
	}
}

//初期化
void Audio::Initialize()
{
	//COMは一度だけ初期化
	if (!comInitialized)
	{
		const HRESULT comResult = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
		if (SUCCEEDED(comResult))
			comInitialized = true;
		else if (comResult != RPC_E_CHANGED_MODE)
		{
			OutputDebugStringA("Audio: COM Initialize Failed\n");
			return;
		}
	}

	//Media Foundationを一度だけ初期化
	if (!mediaFoundationInitialized)
	{
		const HRESULT mfResult = MFStartup(MF_VERSION, MFSTARTUP_FULL);
		if (SUCCEEDED(mfResult))
			mediaFoundationInitialized = true;
		else
			OutputDebugStringA("Audio: Media Foundation Initialize Failed\n");
	}

	if (pXAudio)
		return;

	//XAudio本体とマスターボイスを初期化
	HRESULT hr = XAudio2Create(&pXAudio);
	if (FAILED(hr))
	{
		OutputDebugStringA("Audio: XAudio2Create Failed\n");
		return;
	}

	hr = pXAudio->CreateMasteringVoice(&pMasteringVoice);
	if (FAILED(hr))
	{
		OutputDebugStringA("Audio: CreateMasteringVoice Failed\n");
		pXAudio->Release();
		pXAudio = nullptr;
		return;
	}

	OutputDebugStringA("Audio: Initialize Complete\n");
}

//サウンドファイル(.wav/.mp3)をロード
int Audio::Load(std::string fileName, bool isLoop, int svNum)
{
	//すでに同じファイルを使ってないかチェック
	for (size_t i = 0; i < audioDatas.size(); ++i)
	{
		if (audioDatas[i].fileName == fileName)
			return static_cast<int>(i);
	}

	std::string extension;
	const size_t extensionStart = fileName.find_last_of('.');
	if (extensionStart != std::string::npos)
	{
		extension = fileName.substr(extensionStart);
		std::transform(extension.begin(), extension.end(), extension.begin(),
			[](unsigned char value) { return static_cast<char>(std::tolower(value)); });
	}

	//拡張子でWAVとMP3の読み込み方法を分ける
	std::vector<BYTE> formatBytes;
	std::vector<BYTE> audioBytes;
	bool loaded = false;

	if (extension == ".mp3")
		loaded = DecodeMp3File(fileName, formatBytes, audioBytes);
	else if (extension == ".wav" || extension == ".wave")
		loaded = LoadWaveFile(fileName, formatBytes, audioBytes);

	if (!loaded)
	{
		OutputDebugStringA("Audio: Unsupported or invalid audio file\n");
		return -1;
	}

	//音声データとSourceVoiceを登録
	return RegisterAudio(fileName, isLoop, svNum,
		std::move(formatBytes), std::move(audioBytes));
}

//再生
void Audio::Play(int ID)
{
	if (ID < 0 || ID >= static_cast<int>(audioDatas.size()))
		return;

	AudioData& data = audioDatas[static_cast<size_t>(ID)];
	for (IXAudio2SourceVoice* voice : data.sourceVoices)
	{
		XAUDIO2_VOICE_STATE state{};
		voice->GetState(&state);

		if (state.BuffersQueued == 0)
		{
			if (SUCCEEDED(voice->SubmitSourceBuffer(&data.buffer)))
				voice->Start();
			break;
		}
	}
}

//停止
void Audio::Stop(int ID)
{
	if (ID < 0 || ID >= static_cast<int>(audioDatas.size()))
		return;

	for (IXAudio2SourceVoice* voice : audioDatas[static_cast<size_t>(ID)].sourceVoices)
	{
		voice->Stop();
		voice->FlushSourceBuffers();
	}
}

//シーンごとの解放
void Audio::Release()
{
	for (AudioData& data : audioDatas)
	{
		for (IXAudio2SourceVoice* voice : data.sourceVoices)
		{
			voice->Stop();
			voice->FlushSourceBuffers();
			voice->DestroyVoice();
		}
		data.sourceVoices.clear();
		//音声バッファはAudioDataのvectorが解放する
	}
	audioDatas.clear();
}

//本体も解放
void Audio::AllRelease()
{
	Release();

	if (pMasteringVoice)
	{
		pMasteringVoice->DestroyVoice();
		pMasteringVoice = nullptr;
	}

	if (pXAudio)
	{
		pXAudio->Release();
		pXAudio = nullptr;
	}

	if (mediaFoundationInitialized)
	{
		MFShutdown();
		mediaFoundationInitialized = false;
	}

	if (comInitialized)
	{
		CoUninitialize();
		comInitialized = false;
	}
}
