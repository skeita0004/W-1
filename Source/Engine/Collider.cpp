#include "BoxCollider.hpp"
#include "SphereCollider.hpp"
#include "GameObject.hpp"
#include "Model.hpp"
#include "Transform.hpp"

//コンストラクタ
Collider::Collider() :
    pGameObject_(nullptr)
{
}

//デストラクタ
Collider::~Collider()
{
}

//箱型同士の衝突判定
//引数：boxA	１つ目の箱型判定
//引数：boxB	２つ目の箱型判定
//戻値：接触していればtrue
bool Collider::IsHitBoxVsBox(BoxCollider* boxA, BoxCollider* boxB)
{
    XMFLOAT3 boxPosA = Transform::Float3Add(
        boxA->pGameObject_->GetTransform()->position,
        boxA->center_);
    XMFLOAT3 boxPosB = Transform::Float3Add(
        boxB->pGameObject_->GetTransform()->position,
        boxB->center_);


    if ((boxPosA.x + boxA->size_.x / 2) > (boxPosB.x - boxB->size_.x / 2) &&
        (boxPosA.x - boxA->size_.x / 2) < (boxPosB.x + boxB->size_.x / 2) &&
        (boxPosA.y + boxA->size_.y / 2) > (boxPosB.y - boxB->size_.y / 2) &&
        (boxPosA.y - boxA->size_.y / 2) < (boxPosB.y + boxB->size_.y / 2) &&
        (boxPosA.z + boxA->size_.z / 2) > (boxPosB.z - boxB->size_.z / 2) &&
        (boxPosA.z - boxA->size_.z / 2) < (boxPosB.z + boxB->size_.z / 2))
    {
        return true;
    }
    return false;
}

//箱型と球体の衝突判定
//引数：box	箱型判定
//引数：sphere	２つ目の箱型判定
//戻値：接触していればtrue
bool Collider::IsHitBoxVsCircle(BoxCollider* box, SphereCollider* sphere)
{
    // 球の中心座標
    XMFLOAT3 circlePos = Transform::Float3Add(
        sphere->pGameObject_->GetTransform()->position,
        sphere->center_);

    // 箱の中心座標
    XMFLOAT3 boxPos = Transform::Float3Add(
        box->pGameObject_->GetTransform()->position,
        box->center_);

    // 箱の半分のサイズ
    float halfX = box->size_.x / 2.0f;
    float halfY = box->size_.y / 2.0f;
    float halfZ = box->size_.z / 2.0f;

    // 箱の範囲
    float minX = boxPos.x - halfX;
    float maxX = boxPos.x + halfX;

    float minY = boxPos.y - halfY;
    float maxY = boxPos.y + halfY;

    float minZ = boxPos.z - halfZ;
    float maxZ = boxPos.z + halfZ;

    // 球の中心に最も近い点
    XMFLOAT3 closest;

    closest.x = circlePos.x;
    if (closest.x < minX) closest.x = minX;
    if (closest.x > maxX) closest.x = maxX;

    closest.y = circlePos.y;
    if (closest.y < minY) closest.y = minY;
    if (closest.y > maxY) closest.y = maxY;

    closest.z = circlePos.z;
    if (closest.z < minZ) closest.z = minZ;
    if (closest.z > maxZ) closest.z = maxZ;

    // 距離を計算
    float dx = circlePos.x - closest.x;
    float dy = circlePos.y - closest.y;
    float dz = circlePos.z - closest.z;

    float distanceSquared = dx * dx + dy * dy + dz * dz;

    // 球の半径
    float radius = sphere->size_.x;

    return distanceSquared <= radius * radius;
}
//球体同士の衝突判定
//引数：circleA	１つ目の球体判定
//引数：circleB	２つ目の球体判定
//戻値：接触していればtrue
bool Collider::IsHitCircleVsCircle(SphereCollider* circleA, SphereCollider* circleB)
{
    XMFLOAT3 centerA = circleA->center_;
    XMFLOAT3 positionA = circleA->pGameObject_->GetTransform()->position;
    XMFLOAT3 centerB = circleB->center_;
    XMFLOAT3 positionB = circleB->pGameObject_->GetTransform()->position;

    XMVECTOR v = (XMLoadFloat3(&centerA) + XMLoadFloat3(&positionA))
        - (XMLoadFloat3(&centerB) + XMLoadFloat3(&positionB));

    if (XMVector3Length(v).m128_f32[0] <= circleA->size_.x + circleB->size_.x)
    {
        return true;
    }

    return false;
}

//テスト表示用の枠を描画
//引数：position	オブジェクトの位置
void Collider::Draw(XMFLOAT3 position)
{
    Transform transform;
    transform.position = XMFLOAT3(position.x + center_.x, position.y + center_.y, position.z + center_.z);
    transform.scale = size_;
    transform.Calculation();
    Model::SetTransform(hDebugModel_, transform);
    Renderer::DrawDebug(hDebugModel_);
}
