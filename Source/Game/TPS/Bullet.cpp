#include "Bullet.hpp"

#include "Stage.hpp"

#include "Player.hpp"

#include "BreakableBlock.hpp"
#include "UnbreakableBlock.hpp"
#include "Wall.hpp"

Bullet::Bullet(GameObject* parent)
    : GameObject(parent, "Bullet"), hModel_(0), dir_(0.0f, 0.0f, 0.0f), speed_(10.0f), playerID_(-1), teamID_(-1)
{
}

Bullet::~Bullet()
{
}

void Bullet::Initialize()
{
    hModel_ = Model::Load("Model/TPS/Bullet.fbx");
    AddCollider(new SphereCollider(transform_.position, 10.0f));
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

void Bullet::OnCollision(GameObject* other)
{
    Player* player = dynamic_cast<Player*>(other);

    if (player != nullptr)
    {
        // リスポーン中のプレイヤーには当たらない
        if (player->IsRespawning())
        {
            return;
        }

        // 自分自身には当たらない
        if (player->GetPlayerID() == playerID_)
        {
            return;
        }

        // 同じチームなら硬直
        if (player->GetTeamID() == teamID_)
        {
            KillMe();
            player->Stun();
            return;
        }

        /// 敵チームなら撃破
        if (player->GetTeamID() != teamID_)
        {
            Stage* stage = dynamic_cast<Stage*>(GetParent());

            if (stage != nullptr)
            {
                stage->AddKill(teamID_);
            }

            KillMe();
            player->StartRespawn();
            return;
        }
    }

    if (dynamic_cast<BreakableBlock*>(other) != nullptr ||
        dynamic_cast<UnbreakableBlock*>(other) != nullptr ||
        dynamic_cast<Wall*>(other) != nullptr)
    {
        KillMe();
    }
}

void Bullet::SetPlayerPos(const Transform& playerTransform)
{
    float angle = XMConvertToRadians(playerTransform.rotate.y);

    transform_.position = playerTransform.position;
    transform_.position.y += 50.0f;

    // プレイヤーの正面方向に弾を配置
    transform_.position.x += sinf(angle) * 50.0f;
    transform_.position.z += cosf(angle) * 50.0f;

    // 弾の移動方向
    dir_.x = sinf(angle);
    dir_.y = 0.0f;
    dir_.z = cosf(angle);

    transform_.rotate = playerTransform.rotate;
}