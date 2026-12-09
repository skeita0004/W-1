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
    Instantiate<Stage>(this);
}

void TpsScene::Update()
{
}

void TpsScene::Draw()
{
}

void TpsScene::Release()
{
}
