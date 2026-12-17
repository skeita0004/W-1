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
    AddCollider(new BoxCollider(transform_.position + XMFLOAT3(0, 50, 0), {50, 100, 50}));
}

void Player::Update()
{
    // 自分のコントローラーから入力取得
    XMFLOAT3 stick = Input::GetPadStickL(0.2f, playerID_);

    // 移動
    Move(stick.x, stick.y);

    // 射撃
    if (Input::IsPadButtonDown(XINPUT_GAMEPAD_RIGHT_SHOULDER, playerID_))
    {
        Shot();
    }

    // キーボードは1Pだけ
    if (playerID_ == 0 && Input::IsKeyDown(DIK_SPACE))
    {
        Shot();
    }
    if (playerID_ == 0 && Input::IsKeyDown(DIK_D))
    {
        transform_.rotate.y += 5.0f;
    }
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
    if (fabsf(moveX) < 0.1f && fabsf(moveZ) < 0.1f)
        return;

    // 移動方向から目標角度を計算（度数法）
    float targetAngle = XMConvertToDegrees(atan2f(moveX, moveZ));

    // 現在角度との差
    float diff = targetAngle - transform_.rotate.y;

    // -180～180度に収める
    while (diff > 180.0f) diff -= 360.0f;
    while (diff < -180.0f) diff += 360.0f;

    // 回転
    transform_.rotate.y += diff * 0.8f;

    // 移動
    float speed = 5.0f;
    transform_.position.x += moveX * speed;
    transform_.position.z += moveZ * speed;
}

void Player::Shot()
{
    auto bullet = Instantiate<Bullet>(GetParent());

    // 発射したプレイヤーの情報を渡す
    bullet->SetPlayerPos(transform_);
    bullet->SetPlayerID(playerID_);
}