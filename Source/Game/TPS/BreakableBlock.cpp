#include "BreakableBlock.hpp"
#include "Bullet.hpp"

BreakableBlock::BreakableBlock(GameObject* parent)
    : GameObject(parent, "BrBlock"), hModel_(0), durability_(3)
{
}

BreakableBlock::~BreakableBlock()
{
}

void BreakableBlock::Initialize()
{
    hModel_ = Model::Load("Model/TPS/Block.fbx");
    AddCollider(new BoxCollider(transform_.position + XMFLOAT3(0, 50, 0), {100, 100, 100}));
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

void BreakableBlock::OnCollision(GameObject* pOther)
{
    if (dynamic_cast<Bullet*>(pOther) != nullptr)
    {
        durability_--;

        if (durability_ <= 0)
        {
            KillMe();
        }
    }
}