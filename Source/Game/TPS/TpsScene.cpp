#include "TpsScene.hpp"

#include "Stage.hpp"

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
}

void TpsScene::Update()
{
    const auto& camera{CameraSet::GetVirtualCamera(CameraSet::hNormalCamera)};
    camera->GetFarClip() = 10000;
    camera->GetTransform().SetPosition({0.0f, 400.0f, -800.0f});
    camera->GetTargetTransform().SetPosition({0.0f, 0.0f, 0.0f});
}

void TpsScene::Draw()
{
}

void TpsScene::Release()
{
}
