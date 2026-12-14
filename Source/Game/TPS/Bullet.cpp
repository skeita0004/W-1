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

void Bullet::SetPlayerPos(const Transform& playerTransform)
{
    float angle = playerTransform.rotate.y;

    // プレイヤーの位置を基準にする
    transform_.position = playerTransform.position;
    transform_.position.y += 50.0f; // 弾の高さを調整

    // プレイヤーの正面に弾を配置
    transform_.position.x += sinf(angle) * 50.0f;
    transform_.position.z += cosf(angle) * 50.0f;

    // プレイヤーの向いている方向を設定
    dir_.x = sinf(angle);
    dir_.y = 0.0f;
    dir_.z = cosf(angle);

    // 弾自身もプレイヤーと同じ方向を向く
    transform_.rotate = playerTransform.rotate;

    OutputDebugStringA(
    ("Bullet Angle: " + std::to_string(playerTransform.rotate.y) + "\n").c_str()
    );
}