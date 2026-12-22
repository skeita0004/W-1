// Engine
#include "Model.hpp"
#include "Renderer.hpp"

// Game
#include "Ground.hpp"

// その他
#include <DirectXMath.h>
#include "imgui.h"

using namespace DirectX;
using namespace Config;
using namespace std;

namespace
{
    // 銃の初期値
    const XMFLOAT3 Init_Pos[Ground::Diorama_Max] // 位置
        = {{0.0f,-10.0f,0.0f},{0.0f,-10.0f,50.0f},
           {-80.0f,-10.0f,55.0f},{0.0f,-10.0f,12.0f}};
    const XMFLOAT3 Init_Rot[Ground::Diorama_Max] // 回転
        = {{0.0f,0.0f,0.0f},{0.0f,0.0f,0.0f},
           {0.0f,0.0f,0.0f},{0.0f,0.0f,0.0f}};
    const XMFLOAT3 Init_Sca[Ground::Diorama_Max] // 拡大率
        = {{34.0f,1.0f,12.0f},{1.0f,1.0f,1.0f},
           {0.05f,0.1f,0.05f},{0.1f,0.1f,0.1f}};

}

// コンストラクタ
Ground::Ground(GameObject* parent)
    :GameObject(parent, "Ground"),
    position_{{ 0.0f,0.0f,0.0f }}, // 位置
    rotate_  {{ 0.0f,0.0f,0.0f }}, // 回転
    scale_   {{ 0.0f,0.0f,0.0f }}, // 拡大率
    hModel_(-1) // モデル読み込み
{
}

// デストラクタ
Ground::~Ground()
{
}

// 初期化
void Ground::Initialize()
{
    // モデルデータのロード
    {
        hModel_[Ground_mod]
            = Model::Load("Model/ClayShooting/Game01_Bg00.fbx");
        hModel_[Fence]
            = Model::Load("Model/ClayShooting/Fence01.fbx");
        hModel_[Cactus]
            = Model::Load("Model/ClayShooting/Cactus00.fbx");
        hModel_[Rock]
            = Model::Load("Model/ClayShooting/Rock00.fbx");

        assert(hModel_[Ground_mod] >= 0);
        assert(hModel_[Fence] >= 0);
        assert(hModel_[Cactus] >= 0);
        assert(hModel_[Rock] >= 0);

    }

    // 一応あると楽だからここに
    for (int i = 0; i < Diorama_Max; i++)
    {
        position_[i] = Init_Pos[i];
        rotate_[i]   = Init_Rot[i];
        scale_[i]    = Init_Sca[i];
    }
}

// 更新
void Ground::Update()
{
}

// 描画
void Ground::Draw()
{
    for (int i = 0; i < Diorama_Max; i++)
    {
        transform_.position = position_[i]; // 位置
        transform_.rotate   = rotate_[i];   // 回転
        transform_.scale    = scale_[i];    // 拡大率

        Model::SetTransform(hModel_[i], transform_);
        Renderer::Draw(hModel_[i]);
    }
}

void Ground::Release()
{
}