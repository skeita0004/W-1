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

//コンストラクタ
QuickDrawScene::QuickDrawScene(GameObject * parent)
	: GameObject(parent, "PlayScene")
{
}

//初期化
void QuickDrawScene::Initialize()
{
    //カメラ設定
    auto camera = CameraSet::GetCurrent();
    camera->GetTransform().position = XMFLOAT3(0.0f, 0.8f, -4.0f);
    camera->GetTargetTransform().position = XMFLOAT3(0.0f, 0.0f, 0.0f);

    //背景
    sky_ = new QuickDrawSky(this);
    PushBackChild(sky_);
    sky_->Initialize();

    bgmHandle_ = Audio::Load("Audio/QuickDraw/Game01Bgm00.wav", true);
    Audio::Play(bgmHandle_);

    //左プレイヤー
    leftPlayer_ = new Game01Player(this,"Models/QuickDraw/Cowboy01.fbx",-4.0f,90.0f);
    //leftPlayer_ = new Game01Player(this, "Models/QuickDraw/Tumbleweed03.fbx", -4.0f, 90.0f);

    PushBackChild(leftPlayer_);
    leftPlayer_->Initialize();

    //右プレイヤー
    rightPlayer_ = new Game01Player(this,"Models/QuickDraw/Cowboy02.fbx",4.0f,270.0f);

    PushBackChild(rightPlayer_);
    rightPlayer_->Initialize();

    //地面
    Instantiate<Ground>(this);

    //UI情報
    Instantiate<Infomation>(this);

    //英数字用フォント
    text_.Initialize("Fonts/Rye-Regular.ttf", 42.0f);

    //日本語用フォント
    japaneseText_.Initialize(
        "Fonts/aoyagireisyosimo_ttf_2_01.ttf", 42.0f);

    const ImVec2 size = ImGui::GetIO().DisplaySize;
    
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

    const ImVec2 size = ImGui::GetIO().DisplaySize;
    playSceneButton_.SetScreenSize(size.x, size.y);
    playSceneButton_.Update();
    debugCamera_.Update();

    if (!playSceneButton_.IsGameFinished())
    {
        leftPlayer_->SetFallen(false);
        rightPlayer_->SetFallen(false);
        return;
    }

    const int winner = playSceneButton_.GetWinnerSide();
    leftPlayer_->SetFallen(winner == 1);
    rightPlayer_->SetFallen(winner == -1);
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
