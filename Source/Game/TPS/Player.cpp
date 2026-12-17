#include "Player.hpp"

#include "Input.hpp"
#include "Bullet.hpp"

#include "UnbreakableBlock.hpp"
#include "BreakableBlock.hpp"
#include "Wall.hpp"

Player::Player(GameObject* parent)
    :GameObject(parent, "Player"), hModel_(0), playerID_(0), isHitObstacle_(false)
{
}

Player::~Player()
{
}

void Player::Initialize()
{
    hModel_ = Model::Load("Model/TPS/Player.fbx");
    AddCollider(new BoxCollider(XMFLOAT3(0, 50, 0), {50, 100, 50}));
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
    if (playerID_ == 0 && Input::IsKey(DIK_D))
    {
        transform_.position.x += 5.0f;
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

void Player::OnCollision(GameObject* other)
{
    if (dynamic_cast<Wall*>(other) ||
        dynamic_cast<BreakableBlock*>(other) ||
        dynamic_cast<UnbreakableBlock*>(other))
    {
        isHitObstacle_ = true;
    }
}

void Player::Move(float moveX, float moveZ)
{
    if (fabsf(moveX) < 0.1f && fabsf(moveZ) < 0.1f)
        return;

    float targetAngle = XMConvertToDegrees(atan2f(moveX, moveZ));

    float diff = targetAngle - transform_.rotate.y;

    while (diff > 180.0f) diff -= 360.0f;
    while (diff < -180.0f) diff += 360.0f;

    transform_.rotate.y += diff * 0.8f;

    float speed = 5.0f;

    // X方向
    float oldX = transform_.position.x;
    transform_.position.x += moveX * speed;

    if (IsHitObstacle())
    {
        transform_.position.x = oldX;
    }

    // Z方向
    float oldZ = transform_.position.z;
    transform_.position.z += moveZ * speed;

    if (IsHitObstacle())
    {
        transform_.position.z = oldZ;
    }
}

void Player::Shot()
{
    auto bullet = Instantiate<Bullet>(GetParent());

    // 発射したプレイヤーの情報を渡す
    bullet->SetPlayerPos(transform_);
    bullet->SetPlayerID(playerID_);
}

bool Player::IsHitObstacle()
{
    isHitObstacle_ = false;

    // シーン内のオブジェクトと衝突判定
    Collision(GetParent());

    return isHitObstacle_;
}
