// Engine
#include "Input.hpp"
#include "Model.hpp"
#include "Renderer.hpp"
#include "Audio.hpp"

// Game
#include "Bomb.hpp"

// その他
#include <DirectXMath.h>
#include "imgui.h"

using namespace DirectX;
using namespace Config;
using namespace std;

namespace
{
    // 銃の初期値
    const XMFLOAT3 Init_Pos // 位置
        = { 0.0f,-10.0f,10.0f };
    const XMFLOAT3 Init_Rot // 回転
        = { 0.0f,0.0f,0.0f };
    const XMFLOAT3 Init_Sca // 拡大率
        = { 0.5f,0.5f,0.5f };
}

// コンストラクタ
Bomb::Bomb(GameObject* parent)
    :GameObject(parent, "Bomb"),
    VibrationTimer_{ 0.0f,0.0f,0.0f,0.0f },
    position_{ Init_Pos }, // 位置
    rotate_  { Init_Rot }, // 回転
    scale_   { Init_Sca }, // 拡大率
    hModel_  (-1),  // モデル読み込み
    hSound_  (-1),  // サウンド読み込み
    On_Bomb_{ false,false,false,false }   // 各プレイヤーの爆弾所持状況
{
}

// デストラクタ
Bomb::~Bomb()
{
}

// 初期化
void Bomb::Initialize()
{
    //モデルデータのロード
    {
        hModel_
            = Model::Load("Model/BombGame/Dynamite.fbx");

        assert(hModel_ >= 0);
    }
    // サウンドデータのロード
    {
        hSound_
            = Audio::Load("Audio/BombGame/Explosion_Sound.wav"); // 爆発の音
        assert(hSound_ >= 0);
    }

    textBomb_.Initialize("Fonts/Rye-Regular.ttf", 28.0f);
}

// 更新
void Bomb::Update()
{
    // 爆弾渡しをする
    {
        for (int i = 0; i < Config::PLAYER_NUM; i++)
        {
            if (Input::IsPadButtonDown(XINPUT_GAMEPAD_B, i))
            {

            }
            if (Input::IsPadButtonDown(XINPUT_GAMEPAD_A, i))
            {

            }
            if (Input::IsPadButtonDown(XINPUT_GAMEPAD_X, i))
            {

            }
            if (Input::IsPadButtonDown(XINPUT_GAMEPAD_Y, i))
            {

            }
        }

    }
}

// 描画
void Bomb::Draw()
{
    transform_.position = position_; // 位置
    transform_.rotate   = rotate_;   // 回転
    transform_.scale    = scale_;    // 拡大率

    Model::SetTransform(hModel_, transform_);
    Renderer::Draw(hModel_);

    // ImGui (デバック用)
    {
        //// ======= 銃の位置座標 =======
        //ImGui::Begin("Bomb_position");
        //ImGui::InputFloat("pos.X", &position_[0].x);
        //ImGui::InputFloat("pos.Y", &position_[0].y);
        //ImGui::InputFloat("pos.Z", &position_[0].z);
        //ImGui::End();
        //// ======= 銃の回転 =======
        //ImGui::Begin("Bomb_rotate");
        //ImGui::InputFloat("rot.X", &rotate_[0].x);
        //ImGui::InputFloat("rot.Y", &rotate_[0].y);
        //ImGui::InputFloat("rot.Z", &rotate_[0].z);
        //ImGui::End();
        //// ======= 銃の拡大率 =======
        //ImGui::Begin("Bomb_scale");
        //ImGui::InputFloat("sca.X", &scale_[0].x);
        //ImGui::InputFloat("sca.Y", &scale_[0].y);
        //ImGui::InputFloat("sca.Z", &scale_[0].z);
        //ImGui::End();
    }
}

void Bomb::Release()
{
}
