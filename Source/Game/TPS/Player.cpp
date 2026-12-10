#include "Player.hpp"

#include "Input.hpp"
#include "Bullet.hpp"

Player::Player(GameObject* parent)
    :GameObject(parent, "Player"), hModel_(0), playerID_(0)
{
}

Player::~Player()
{
}

void Player::Initialize()
{
    hModel_ = Model::Load("Model/TPS/Player.fbx");
}

void Player::Update()
{
    // PlayerIDと同じ番号のコントローラーから入力を取得
    XMFLOAT3 stick = Input::GetPadStickL(0.2f, playerID_);

    Move(stick.x, stick.y);
}

void Player::Draw()
{
    Model::SetTransform(hModel_, transform_);
    Renderer::Draw(hModel_);
}

void Player::Release()
{
}

void Player::Move(float moveX, float moveZ)
{
    if (Input::IsPadButtonDown(XINPUT_GAMEPAD_RIGHT_SHOULDER,playerID_))
    {
        Shot();
    }

    // 入力がない場合は回転させない
    if (moveX == 0.0f && moveZ == 0.0f)
        return;

    // 移動方向から目標角度を計算
    float targetAngle = atan2f(moveX, moveZ);

    // 現在の角度
    float currentAngle = transform_.rotate.y;

    // 角度の差を計算（-PI～PIに補正）
    float diff = targetAngle - currentAngle;

    while (diff > XM_PI)
        diff -= XM_2PI;

    while (diff < -XM_PI)
        diff += XM_2PI;

    // 徐々に回転
    float rotateSpeed = 0.15f;

    transform_.rotate.y += diff * rotateSpeed;

    // 移動
    transform_.position.x += moveX;
    transform_.position.z += moveZ;
}

void Player::Shot()
{
    auto bullet = Instantiate<Bullet>(this);

    // プレイヤーの正面に弾を配置
    XMFLOAT3 pos = transform_.position;

    float angle = transform_.rotate.y;

    pos.x += sinf(angle) * 50.0f;
    pos.z += cosf(angle) * 50.0f;

    bullet->SetPosition(pos);

    // プレイヤーの向いている方向を渡す
    XMFLOAT3 direction;
    direction.x = sinf(angle);
    direction.y = 0.0f;
    direction.z = cosf(angle);

    bullet->SetDir(direction);
}
