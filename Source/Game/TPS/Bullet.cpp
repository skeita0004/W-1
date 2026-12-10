#include "Bullet.hpp"

Bullet::Bullet(GameObject* parent)
    : GameObject(parent, "Bullet"), hModel_(0), dir_(0.0f, 0.0f, 0.0f), speed_(10.0f)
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
    transform_.position.x += dir_.x * speed_;
    transform_.position.y += dir_.y * speed_;
    transform_.position.z += dir_.z * speed_;
}

void Bullet::Draw()
{
    Model::SetTransform(hModel_, transform_);
    Renderer::Draw(hModel_);
}

void Bullet::Release()
{
}

void Bullet::SetDir(XMFLOAT3 dir)
{
    dir_ = dir;
}
