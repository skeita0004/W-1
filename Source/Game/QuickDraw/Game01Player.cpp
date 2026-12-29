
#include "Game01Player.hpp"
#include "Model.hpp"
#include "FbxParts.hpp"

#include <cassert>
#include <algorithm>
#include <limits>

Game01Player::Game01Player(
    GameObject* parent,
    const std::string& modelPath,
    float posX,
    float posZ,
    float rotateY)
    : GameObject(parent, "Game01Player"),modelPath_(modelPath),defaultRotateY_(rotateY)
{
    //初期位置
    transform_.position = XMFLOAT3(posX,0.0f,posZ);

    //拡大率
    transform_.scale = XMFLOAT3(1.5f,1.5f,1.5f);
    //transform_.scale = XMFLOAT3(40.487f, 241.060f, 30.115f);

    //初期回転
    transform_.rotate = XMFLOAT3(0.0f,defaultRotateY_,0.0f);
}

void Game01Player::Initialize()
{
    //モデル読み込み
    hModel_ = Model::Load(modelPath_);
    assert(hModel_ >= 0 && "FBX model could not be loaded");
    if (hModel_ < 0)
        return;

    const Model::ModelData* modelData = Model::GetModelData(hModel_);
    assert(modelData != nullptr && modelData->pFbx != nullptr);
    assert(modelData != nullptr && !modelData->pFbx->GetParts().empty() &&
        "FBX contains no mesh parts");
    assert(GetTriangleCount() > 0 && "FBX contains no drawable triangles");

    idleAnimationLoaded_ = Model::SetAnimation(hModel_, "idle", true, 1.0f);
    assert(idleAnimationLoaded_ && "FBX idle animation stack was not found");
}

void Game01Player::Update()
{
    if (hModel_ >= 0)
        Model::Update(hModel_);
}

void Game01Player::Draw()
{
    if (hModel_ < 0)
        return;

    Model::SetTransform(hModel_, transform_);
    if (debugWireframe_)
        Renderer::DrawDebug(hModel_);
    else
        Renderer::Draw(hModel_);
}

void Game01Player::Release()
{
}

int Game01Player::GetMeshPartCount() const
{
    if (hModel_ < 0)
        return 0;

    const Model::ModelData* modelData = Model::GetModelData(hModel_);
    if (modelData == nullptr || modelData->pFbx == nullptr)
        return 0;

    return static_cast<int>(modelData->pFbx->GetParts().size());
}

int Game01Player::GetTriangleCount() const
{
    if (hModel_ < 0)
        return 0;

    const Model::ModelData* modelData = Model::GetModelData(hModel_);
    if (modelData == nullptr || modelData->pFbx == nullptr)
        return 0;

    int triangleCount = 0;
    for (FbxParts* part : modelData->pFbx->GetParts())
    {
        for (int indexCount : part->GetIndexCountArray())
            triangleCount += indexCount / 3;
    }

    return triangleCount;
}

XMFLOAT3 Game01Player::GetModelSize() const
{
    if (hModel_ < 0)
        return XMFLOAT3(0.0f, 0.0f, 0.0f);

    const Model::ModelData* modelData = Model::GetModelData(hModel_);
    if (modelData == nullptr || modelData->pFbx == nullptr || modelData->pFbx->GetParts().empty())
        return XMFLOAT3(0.0f, 0.0f, 0.0f);

    XMFLOAT3 minimum = XMFLOAT3(
        (std::numeric_limits<float>::max)(),
        (std::numeric_limits<float>::max)(),
        (std::numeric_limits<float>::max)());
    XMFLOAT3 maximum = XMFLOAT3(
        (std::numeric_limits<float>::lowest)(),
        (std::numeric_limits<float>::lowest)(),
        (std::numeric_limits<float>::lowest)());

    for (FbxParts* part : modelData->pFbx->GetParts())
    {
        XMFLOAT3 partMinimum;
        XMFLOAT3 partMaximum;
        part->GetVertexBounds(&partMinimum, &partMaximum);
        minimum.x = (std::min)(minimum.x, partMinimum.x);
        minimum.y = (std::min)(minimum.y, partMinimum.y);
        minimum.z = (std::min)(minimum.z, partMinimum.z);
        maximum.x = (std::max)(maximum.x, partMaximum.x);
        maximum.y = (std::max)(maximum.y, partMaximum.y);
        maximum.z = (std::max)(maximum.z, partMaximum.z);
    }

    return XMFLOAT3(
        (maximum.x - minimum.x) * transform_.scale.x,
        (maximum.y - minimum.y) * transform_.scale.y,
        (maximum.z - minimum.z) * transform_.scale.z);
}

void Game01Player::SetFallen(bool fallen)
{
    if (isFallen_ == fallen)
        return;

    isFallen_ = fallen;
    const bool animationLoaded = Model::SetAnimation(
        hModel_, fallen ? "death" : "idle", !fallen, 1.0f);
    assert(animationLoaded && "FBX animation stack was not found");
}
