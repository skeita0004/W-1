#include "01PlayScene.hpp"
#include "Audio.hpp"
//#include "Player_L.hpp"
//#include "Player_R.hpp"
#include "Game01Player.hpp"
#include "01Ground.hpp"
//#include "Enemy.hpp"
#include "01Infomation.hpp"
#include "FontText.hpp"
#include "GUIbutton.hpp"
#include <Imgui.h>
#include <cassert>
#include <CameraSet.hpp>
#include "QuickDrawSky.hpp"
#include "DebugCamera.hpp"
#include <array>
#include <string>

//コンストラクタ
QuickDrawScene::QuickDrawScene(GameObject* parent)
    : GameObject(parent, "PlayScene")
{
}

//初期化
void QuickDrawScene::Initialize()
{
    //カメラ設定
    auto camera = CameraSet::GetCurrent();
    camera->GetTransform().position = XMFLOAT3(0.0f, 2.5f, -4.0f);
    camera->GetTargetTransform().position = XMFLOAT3(0.0f, 0.0f, 0.0f);

    //背景
    sky_ = new QuickDrawSky(this);
    PushBackChild(sky_);
    sky_->Initialize();

    bgmHandle_ = Audio::Load("Audio/QuickDraw/Game01Bgm00.wav", true);
    Audio::Play(bgmHandle_);

    //4人を四隅に置き、中央を向かせる
    const std::array<std::string, PlaySceneButton::PLAYER_COUNT> playerModels = {
        "Models/QuickDraw/Cowboy01.fbx",
        "Models/QuickDraw/Cowboy02.fbx",
        "Models/QuickDraw/Cowboy03.fbx",
        "Models/QuickDraw/Cowboy04.fbx"
    };
    const std::array<XMFLOAT3, PlaySceneButton::PLAYER_COUNT> playerPositions = {
        XMFLOAT3(-2.8f, 0.0f, 1.8f),
        XMFLOAT3(2.8f, 0.0f, 1.8f),
        XMFLOAT3(-2.8f, 0.0f, -1.8f),
        XMFLOAT3(2.8f, 0.0f, -1.8f)
    };
    const std::array<float, PlaySceneButton::PLAYER_COUNT> playerRotations = {
        123.0f, 237.0f, 57.0f, 303.0f
    };

    for (int i = 0; i < PlaySceneButton::PLAYER_COUNT; ++i)
    {
        players_[i] = new Game01Player(
            this,
            playerModels[i],
            playerPositions[i].x,
            playerPositions[i].z,
            playerRotations[i]);
        PushBackChild(players_[i]);
        players_[i]->Initialize();
    }

    //地面
    Instantiate<Ground>(this);

    //UI情報
    Instantiate<Infomation>(this);

    //英数字用フォント
    text_.Initialize("Fonts/Rye-Regular.ttf", 42.0f);

    //日本語用フォント
    japaneseText_.Initialize(
        "Fonts/aoyagireisyosimo_ttf_2_01.ttf", 42.0f);

    //ボタン配置と同じメインビューポートのサイズを使用する
    const ImVec2 size = ImGui::GetMainViewport()->Size;

    playSceneButton_.Initialize(
        size.x,
        size.y,
        &text_,
        &japaneseText_,
        &timer_
    );

    //でばっくかめら
    debugCamera_.Initialize();
}

//更新
void QuickDrawScene::Update()
{
    resetDebugWindowThisFrame_ = ImGui::IsKeyPressed(ImGuiKey_F1);

    if (debugCameraToggleRequested_)
    {
        debugCameraEnabled_ = !debugCameraEnabled_;

        if (debugCameraEnabled_)
            debugCamera_.Enable();
        else
            debugCamera_.Disable();

        debugCameraToggleRequested_ = false;
    }

    //ウィンドウサイズ変更後のビューポートサイズをボタン配置へ反映する
    const ImVec2 size = ImGui::GetMainViewport()->Size;
    playSceneButton_.SetScreenSize(size.x, size.y);
    playSceneButton_.Update();
    debugCamera_.Update();

    for (int i = 0; i < PlaySceneButton::PLAYER_COUNT; ++i)
    {
        players_[i]->SetFallen(playSceneButton_.ShouldPlayerFall(i));
    }
}

//描画
void QuickDrawScene::Draw()
{
    playSceneButton_.Draw();

    //デバッグカメラのON/OFFボタン
#ifdef _DEBUG
    if (resetDebugWindowThisFrame_)
    {
        ImGui::SetNextWindowPos(
            ImGui::GetMainViewport()->Pos,
            ImGuiCond_Always
        );

        ImGui::SetNextWindowSize(
            ImVec2(300.0f, 150.0f),
            ImGuiCond_Always
        );
    }
    ImGui::Begin("Debag Camera");

    if (ImGui::Button(debugCameraEnabled_ ? "DebugCamera OFF" : "DebugCamera ON"))
        debugCameraToggleRequested_ = true;

    ImGui::End();

#endif
}

//開放
void QuickDrawScene::Release()
{
    if (bgmHandle_ >= 0)
        Audio::Stop(bgmHandle_);
    playSceneButton_.Reset();
    text_.Release();
    japaneseText_.Release();
}
