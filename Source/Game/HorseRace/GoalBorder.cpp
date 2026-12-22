#include "GoalBorder.h"

GoalBorder::GoalBorder(GameObject* parent)
    :GameObject(parent, "GoalBorder"), hModel_(-1)
{
}

void GoalBorder::Initialize()
{
    hModel_ = Model::Load("Model/HorseRace/GoalBorder.fbx");
    assert(hModel_ >= 0);
    transform_.position = XMFLOAT3(0, 0, 25000);
    transform_.scale = XMFLOAT3(1, 1, 1);
}

void GoalBorder::Update()
{
}

void GoalBorder::Draw()
{
    Model::SetTransform(hModel_, transform_);
    Renderer::Draw(hModel_);
}

void GoalBorder::Release()
{
}
