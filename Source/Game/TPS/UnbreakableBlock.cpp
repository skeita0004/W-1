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
    AddCollider(new BoxCollider(transform_.position + XMFLOAT3(0, 50, 0), {100, 100, 100}));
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

void UnbreakableBlock::OnCollision(GameObject* pOther)
{
    if (pOther == nullptr) return;
}
