#include "Player.hpp"

#include "Input.hpp"
#include "Bullet.hpp"

#include "UnbreakableBlock.hpp"
#include "BreakableBlock.hpp"
#include "Wall.hpp"

#include "DeltaTime.hpp"

Player::Player(GameObject* parent)
    :GameObject(parent, "Player"), hModel_(0), playerID_(0), isHitObstacle_(false), teamID_(0), shotTimer_(0.0f), shotInterval_(0.7f), isStun_(false), stunTimer_(0.0f),
    isRespawning_(false), respawnTimer_(0.0f), respawnTime_(3.0f), isBlinking_(false), blinkTimer_(0.0f), blinkInterval_(0.2f), blinkDuration_(2.0f), blinkSwitchTimer(0.0f)
{
}

Player::~Player()
{
}

void Player::Initialize()
{
    hModel_ = Model::Load("Model/TPS/Player.fbx");
    AddCollider(new BoxCollider(XMFLOAT3(0, 50, 0), {50, 100, 50}));
    spawnPos_ = transform_.position;
}

void Player::Update()
{
    // 点滅処理
    if (isBlinking_)
    {
        blinkTimer_ += DeltaTime::DeltaTime();

        // 点滅終了
        if (blinkTimer_ >= blinkDuration_)
        {
            isBlinking_ = false;
            EnableDraw();
        }
        else
        {
            // 表示・非表示を切り替える
            blinkSwitchTimer += DeltaTime::DeltaTime();

            if (blinkSwitchTimer >= blinkInterval_)
            {
                blinkSwitchTimer = 0.0f;

                if (IsEnableDraw())
                {
                    DisableDraw();
                }
                else
                {
                    EnableDraw();
                }
            }
        }
    }

    if (isRespawning_)
    {
        respawnTimer_ += DeltaTime::DeltaTime();

        if (respawnTimer_ >= respawnTime_)
        {
            Respawn();
        }

        return;
    }

    // スタン中は操作できない
    if (isStun_)
    {
        stunTimer_ += DeltaTime::DeltaTime();
        if (stunTimer_ >= 3.0f)
        {
            isStun_ = false;
            stunTimer_ = 0.0f;
            transform_.position.y = 0.0f; // 元の位置に戻す
        }
        return;
    }
    else
    {
        // 射撃タイマー更新
        if (shotTimer_ > 0.0f)
        {
            shotTimer_ -= DeltaTime::DeltaTime();
        }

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

        if(playerID_ == 0)
        {
            // キーボードは1Pだけ
            if (Input::IsKeyDown(DIK_Q))
            {
                Respawn();
            }
        }
    }
   

}
void Player::Draw()
{
    if (isRespawning_)
        return;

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

void Player::Stun()
{
    isStun_ = true;
    transform_.position.y = 100.0f; // 上に浮かせる
}

void Player::StartRespawn()
{
    if (isRespawning_)
        return;

    isRespawning_ = true;
    respawnTimer_ = 0.0f;

    // スタン解除
    isStun_ = false;
    stunTimer_ = 0.0f;
}

void Player::SetSpawnPos(XMFLOAT3 pos)
{
    SetPosition(pos);
    spawnPos_ = pos;
}

void Player::Respawn()
{
    SetPosition(spawnPos_);

    transform_.rotate = XMFLOAT3(0, 0, 0);

    // リスポーン状態解除
    isRespawning_ = false;
    respawnTimer_ = 0.0f;

    // スタン状態解除
    isStun_ = false;
    stunTimer_ = 0.0f;

    // 射撃タイマーリセット
    shotTimer_ = 0.0f;

    // 点滅開始
    isBlinking_ = true;
    blinkTimer_ = 0.0f;
    blinkSwitchTimer = 0.0f;

    EnableDraw();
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

    float speed = 20.0f;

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
    // クールタイム中なら撃てない
    if (shotTimer_ > 0.0f)
        return;

    auto bullet = Instantiate<Bullet>(GetParent());

    bullet->SetPlayerPos(transform_);
    bullet->SetPlayerID(playerID_);
    bullet->SetTeamID(teamID_);

    // 3秒のクールタイム開始
    shotTimer_ = shotInterval_;
}

bool Player::IsHitObstacle()
{
    isHitObstacle_ = false;

    // シーン内のオブジェクトと衝突判定
    Collision(GetParent());

    return isHitObstacle_;
}
