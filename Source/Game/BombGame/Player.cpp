// Engine
#include "Input.hpp"
#include "Model.hpp"
#include "Renderer.hpp"

// Game
#include "Player.hpp"

// その他
#include <DirectXMath.h>
#include "imgui.h"

using namespace DirectX;
using namespace Config;
using namespace std;

namespace
{
    // プレイヤーの初期値
    const XMFLOAT3 Init_Pos // 位置
        = { 0.0f,-10.0f,15.0f };
    const XMFLOAT3 Init_Rot // 回転
        = { 0.0f,0.0f,0.0f };
    const XMFLOAT3 Init_Sca // 拡大率
        = { 0.15f,0.15f,0.15f };
}

// コンストラクタ
Player::Player(GameObject* parent)
    :GameObject(parent, "Player"),
    position_{ Init_Pos }, // 位置
    rotate_  { Init_Rot }, // 回転
    scale_   { Init_Sca }, // 拡大率
    hModel_  (-1)  // モデル読み込み
{
}

// デストラクタ
Player::~Player()
{
}

// 初期化
void Player::Initialize()
{
    //モデルデータのロード
    {
        hModel_
            = Model::Load("Model/BombGame/Cowboy02.fbx");

        assert(hModel_ >= 0);
    }

    textPlayer_.Initialize("Fonts/Rye-Regular.ttf", 28.0f);
}

// 更新
void Player::Update()
{
}

// 描画
void Player::Draw()
{
    transform_.position = position_; // 位置
    transform_.rotate   = rotate_;   // 回転
    transform_.scale    = scale_;    // 拡大率

    Model::SetTransform(hModel_, transform_);
    Renderer::Draw(hModel_);

    // ImGui (デバック用)
    {
        //// ======= 銃の位置座標 =======
        //ImGui::Begin("Player_position");
        //ImGui::InputFloat("pos.X", &position_[0].x);
        //ImGui::InputFloat("pos.Y", &position_[0].y);
        //ImGui::InputFloat("pos.Z", &position_[0].z);
        //ImGui::End();
        //// ======= 銃の回転 =======
        //ImGui::Begin("Player_rotate");
        //ImGui::InputFloat("rot.X", &rotate_[0].x);
        //ImGui::InputFloat("rot.Y", &rotate_[0].y);
        //ImGui::InputFloat("rot.Z", &rotate_[0].z);
        //ImGui::End();
        //// ======= 銃の拡大率 =======
        //ImGui::Begin("Player_scale");
        //ImGui::InputFloat("sca.X", &scale_[0].x);
        //ImGui::InputFloat("sca.Y", &scale_[0].y);
        //ImGui::InputFloat("sca.Z", &scale_[0].z);
        //ImGui::End();
    }
}

void Player::Release()
{
}
