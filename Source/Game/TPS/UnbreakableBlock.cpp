#include "UnbreakableBlock.hpp"

UnbreakableBlock::UnbreakableBlock(GameObject* parent)
    : GameObject(parent, "UnBlock"), hModel_(0)
{
}

UnbreakableBlock::~UnbreakableBlock()
{
}

void UnbreakableBlock::Initialize()
{
    hModel_ = Model::Load("Model/TPS/unBlock.fbx");
}

void UnbreakableBlock::Update()
{
}

void UnbreakableBlock::Draw()
{
    Model::SetTransform(hModel_, transform_);
    Renderer::Draw(hModel_);
}

void UnbreakableBlock::Release()
{
}
