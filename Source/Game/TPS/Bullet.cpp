#include "Bullet.hpp"

Bullet::Bullet(GameObject* parent)
    : GameObject(parent, "Bullet"), hModel_(0)
{
}

Bullet::~Bullet()
{
}

void Bullet::Initialize()
{
    hModel_ = Model::Load("Model/TPS/Bullet.fbx");
}

void Bullet::Update()
{
}

void Bullet::Draw()
{
    Model::SetTransform(hModel_, transform_);
    Renderer::Draw(hModel_);
}

void Bullet::Release()
{
}
