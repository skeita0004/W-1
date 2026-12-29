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
        "Models/QuickDraw/Cowboy_01.fbx",
        "Models/QuickDraw/Cowboy_02.fbx",
        "Models/QuickDraw/Cowboy_03.fbx",
        "Models/QuickDraw/Cowboy_04.fbx"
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
    if (resetDebugWindowThisFrame_)
        debugWindowOpen_ = true;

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
        players_[i]->SetDebugWireframe(modelWireframeEnabled_);
        players_[i]->SetRotationOffset(modelPitchOffset_, modelFacingOffset_);
        players_[i]->SetFallen(playSceneButton_.ShouldPlayerFall(i));
    }
}

//描画
void QuickDrawScene::Draw()
{
    playSceneButton_.Draw();

    if (!debugWindowOpen_)
        return;

    if (resetDebugWindowThisFrame_)
    {
        ImGui::SetNextWindowFocus();
        ImGui::SetNextWindowPos(
            ImGui::GetMainViewport()->Pos,
            ImGuiCond_Always
        );

        ImGui::SetNextWindowSize(
            ImVec2(760.0f, 300.0f),
            ImGuiCond_Always
        );
    }
    else
    {
        ImGui::SetNextWindowSize(ImVec2(760.0f, 300.0f), ImGuiCond_FirstUseEver);
    }
    if (ImGui::Begin("Debug Camera", &debugWindowOpen_))
    {
        ImGui::SetWindowFontScale(0.45f);
        if (ImGui::Button(debugCameraEnabled_ ? "DebugCamera OFF" : "DebugCamera ON"))
            debugCameraToggleRequested_ = true;
        ImGui::SameLine();
        ImGui::Checkbox("Model wireframe", &modelWireframeEnabled_);
        ImGui::SliderFloat("Model X rotation", &modelPitchOffset_, -180.0f, 180.0f, "%.0f deg");
        ImGui::SliderFloat("Facing Y offset", &modelFacingOffset_, -180.0f, 180.0f, "%.0f deg");

        auto camera = CameraSet::GetCurrent();
        const XMFLOAT3 cameraPosition = camera->GetTransform().position;
        ImGui::Text("Camera: (%.2f, %.2f, %.2f)",
            cameraPosition.x, cameraPosition.y, cameraPosition.z);

        const std::array<const char*, PlaySceneButton::PLAYER_COUNT> playerNames = {
            "Cowboy_01", "Cowboy_02", "Cowboy_03", "Cowboy_04"
        };
        for (int i = 0; i < PlaySceneButton::PLAYER_COUNT; ++i)
        {
            const XMFLOAT3 position = players_[i]->GetWorldPosition();
            const XMFLOAT3 scale = players_[i]->GetModelScale();
            const XMFLOAT3 modelSize = players_[i]->GetModelSize();
            ImGui::Text("%s loaded:%s handle:%d pos:(%.2f, %.2f, %.2f) scale:(%.3f, %.3f, %.3f) idle:%s",
                playerNames[i],
                players_[i]->IsModelLoaded() ? "yes" : "no",
                players_[i]->GetModelHandle(),
                position.x, position.y, position.z,
                scale.x, scale.y, scale.z,
                players_[i]->IsIdleAnimationLoaded() ? "yes" : "no");
            ImGui::Text("  mesh parts: %d  triangles: %d",
                players_[i]->GetMeshPartCount(), players_[i]->GetTriangleCount());
            ImGui::Text("  model size XYZ: (%.3f, %.3f, %.3f)",
                modelSize.x, modelSize.y, modelSize.z);

            std::string buttonLabel = std::string("Focus ") + playerNames[i];
            if (ImGui::Button(buttonLabel.c_str()))
                FocusCameraOnPlayer(i);
            if (i + 1 < PlaySceneButton::PLAYER_COUNT)
                ImGui::SameLine();
        }
    }

    ImGui::End();
}

//指定したCowboyの位置にカメラを合わせる(Con)
void QuickDrawScene::FocusCameraOnPlayer(int playerIndex)
{
    if (playerIndex < 0 || playerIndex >= PlaySceneButton::PLAYER_COUNT)
        return;

    if (debugCameraEnabled_)
    {
        debugCamera_.Disable();
        debugCameraEnabled_ = false;
    }

    const XMFLOAT3 target = players_[playerIndex]->GetWorldPosition();
    auto camera = CameraSet::GetCurrent();
    camera->GetTransform().position = XMFLOAT3(
        target.x, target.y + 2.0f, target.z - 6.0f);
    camera->GetTargetTransform().position = target;
    camera->GetTargetTransform().rotate = XMFLOAT3(0.0f, 0.0f, 0.0f);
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
