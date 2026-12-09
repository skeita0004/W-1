#include "BreakableBlock.hpp"

BreakableBlock::BreakableBlock(GameObject* parent)
    : GameObject(parent, "BrBlock"), hModel_(0)
{
}

BreakableBlock::~BreakableBlock()
{
}

void BreakableBlock::Initialize()
{
    hModel_ = Model::Load("Model/TPS/Block.fbx");
}

void BreakableBlock::Update()
{
}

void BreakableBlock::Draw()
{
    Model::SetTransform(hModel_, transform_);
    Renderer::Draw(hModel_);
}

void BreakableBlock::Release()
{
}
