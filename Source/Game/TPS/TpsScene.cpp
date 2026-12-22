#include "TpsScene.hpp"

#include "Stage.hpp"

#include "MatchHeader.hpp"

#include "SceneManager.hpp"
#include "DeltaTime.hpp"

TpsScene::TpsScene(GameObject* parent)
    :GameObject(parent, "TpsScene")
{
}

TpsScene::~TpsScene()
{
}

void TpsScene::Initialize()
{
    Instantiate<Stage>(GetParent());

    Instantiate<MatchHeader>(GetParent());

    gameTime_ = 60.0f;

    text_ = new Text();
    text_->Initialize();
}

void TpsScene::Update()
{
    gameTime_ -= DeltaTime::DeltaTime();

    const auto& camera{CameraSet::GetVirtualCamera(CameraSet::hNormalCamera)};
    camera->GetFarClip() = 10000;
    camera->GetTransform().SetPosition({0.0f, 800.0f, -400.0f});
    camera->GetTargetTransform().SetPosition({0.0f, 0.0f, 0.0f});

    if (gameTime_ <= 0.0f)
    {
        // シーンを切り替える
        SceneManager* sceneManager = (SceneManager*)GetParent();
        sceneManager->ChangeScene(SceneManager::SceneID::RESULT);
    }
}

void TpsScene::Draw()
{
}

void TpsScene::Release()
{
}
