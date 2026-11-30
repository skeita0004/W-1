// Engine
#include "Input.hpp"
#include "Model.hpp"
#include "Renderer.hpp"
#include "Audio.hpp"
//#include "SceneManager.hpp"
#include "CameraSet.hpp"

// Game
#include "Clay.hpp"

// その他
#include <DirectXMath.h>
#include <algorithm>
#include <cmath>
#include <random>
#include <cfloat>
#include "imgui.h"

using namespace DirectX;
using namespace Config;

// staticメンバの実体 ※これ書かないとスコア加算されない
int Clay::TotalScore_[PLAYER_NUM] = {};

namespace
{
    // クレーの初期値（仮）
    const XMFLOAT3 Init_Pos[Clay::Clay_Max] = {
        { 13.0f, 3.0f, 1.0f},
        {  6.8f, 1.0f, 0.0f},
        { -4.4f, 0.0f, 2.0f},
        {  4.2f, 2.0f, 0.0f},
        {-12.2f, 0.0f, 2.0f},
        {  0.4f, 1.0f, -1.0f}
    };
    const XMFLOAT3 Init_Rot[Clay::Clay_Max] = {
        {0.0f,0.0f,0.0f},
        {0.0f,0.0f,0.0f},
        {0.0f,0.0f,0.0f},
        {0.0f,0.0f,0.0f},
        {0.0f,0.0f,0.0f},
        {0.0f,0.0f,0.0f}
    };
    const XMFLOAT3 Init_Sca[Clay::Clay_Max] = {
        {0.4f,0.4f,0.4f},
        {0.4f,0.4f,0.4f},
        {0.4f,0.4f,0.4f},
        {0.3f,0.3f,0.3f},
        {0.3f,0.3f,0.3f},
        {0.3f,0.3f,0.3f}
    };

    const int InitialScore[Clay::Clay_Max] // 各スコア
        = {15, 15, 15, 25, 25, -50};

    // 速度タイプごとの移動量（1フレームあたり）
    constexpr float SpeedValues[] = {0.1f, 0.175f, 0.275f};

    // 当たり判定
    constexpr float HitRadius = 50.0f;

    // 移動範囲
    const float Field_Left  = -25.0f;  // これより左へ行くと右端へ戻る
    const float Field_Right = 25.0f;   // これより右へ行くと左端へ戻る
    const float Field_Up    = 5.5f;    // 上限（ここで下降に切り替え）
    const float Field_Down  = -5.5f;   // 下限（ここで上昇に切り替え）
}

//コンストラクタ
Clay::Clay(GameObject* parent)
    :GameObject(parent, "Clay"),
    position_{{ 0.0f,0.0f,0.0f }}, // 位置
    rotate_{{ 0.0f,0.0f,0.0f }}, // 回転
    scale_{{ 0.0f,0.0f,0.0f }}, // 拡大率
    HitRange{(HitRadius)}, // 当たり判定の大きさ
    hModel_{(-1)},   // モデル番号
    hSound_{(-1)},   // サウンド読み込み
    OnDown_{true},   // 下がるか上がるかのフラグ　    ※ true：下がる / false：上がる
    IsDead_{false},  // クレーの死亡しているかフラグ  ※ true：死亡 / false：生存
    Score_{(15,15,15,25,25,-50, 0)}  // 各種スコア
{
    for (int i = 0; i < ClayType_Max; ++i)
    {
        hModel_[i] = -1;
        hSound_[i] = -1;
    }
}

//デストラクタ
//Clay::~Clay()
//{
//}
Clay::~Clay() = default;

//初期化
void Clay::Initialize()
{
    // ここで合計スコアをリセット
    ScoreReset();

    // モデルデータのロード
    {
        hModel_[Clay_A]
            = Model::Load("Model/ClayShooting/Dish00.fbx");
        hModel_[Clay_B]
            = Model::Load("Model/ClayShooting/Dish00.fbx");
        hModel_[Clay_C]
            = Model::Load("Model/ClayShooting/Dish00.fbx");
        hModel_[Bottle_A]
            = Model::Load("Model/ClayShooting/bin_mock.fbx");
        hModel_[Bottle_B]
            = Model::Load("Model/ClayShooting/bin_mock.fbx");
        hModel_[Bomb]
            = Model::Load("Model/ClayShooting/bin_mock.fbx");

        assert(hModel_[Clay_A] >= 0);
        assert(hModel_[Clay_B] >= 0);
        assert(hModel_[Clay_C] >= 0);
        assert(hModel_[Bottle_A] >= 0);
        assert(hModel_[Bottle_B] >= 0);
        assert(hModel_[Bomb] >= 0);
    }

    // サウンドデータのロード
    {
        hSound_[Clay_A]
            = Audio::Load("Audio/ClayShooting/Glass_Breaks.wav"); // クレーが壊れる音
        hSound_[Clay_B]
            = Audio::Load("Audio/ClayShooting/Glass_Breaks.wav"); // クレーが壊れる音
        hSound_[Clay_C]
            = Audio::Load("Audio/ClayShooting/Glass_Breaks.wav"); // クレーが壊れる音
        hSound_[Bottle_A]
            = Audio::Load("Audio/ClayShooting/Bottle_Breaks.wav");  // 空き瓶が割れる音
        hSound_[Bottle_B]
            = Audio::Load("Audio/ClayShooting/Bottle_Breaks.wav");  // 空き瓶が割れる音
        hSound_[Bomb]
            = Audio::Load("Audio/ClayShooting/Explosion_Sound.wav");           // 爆弾の爆発音

        assert(hSound_[Clay_A] >= 0);
        assert(hSound_[Clay_B] >= 0);
        assert(hSound_[Clay_C] >= 0);
        assert(hSound_[Bottle_A] >= 0);
        assert(hSound_[Bottle_B] >= 0);
        assert(hSound_[Bomb] >= 0);
    }

    // 軌道・速度は飛行物ごとに独立してランダムに決定する。
    std::random_device seed;
    std::mt19937 randomEngine(seed());
    std::uniform_int_distribution<int> orbitDistribution(0, 3);
    std::uniform_int_distribution<int> speedDistribution(0, 2);
    std::uniform_real_distribution<float> phaseDistribution(0.0f, XM_2PI);

    for (int i = 0; i < Clay_Max; ++i)
    {
        position_[i] = Init_Pos[i];
        rotate_[i] = XMFLOAT3(0.0f, 0.0f, 0.0f);
        scale_[i] = Init_Sca[i];
        Score_[i] = InitialScore[i];
        IsDead_[i] = false;
        OnDown_[i] = false;

        orbitType_[i] = static_cast<OrbitType>(orbitDistribution(randomEngine));
        speedType_[i] = static_cast<SpeedType>(speedDistribution(randomEngine));
        moveSpeed_[i] = SpeedValues[static_cast<int>(speedType_[i])];
        curvePhase_[i] = phaseDistribution(randomEngine);
    }

    textClay_.Initialize("Fonts/Rye-Regular.ttf", 28.0f);
}

//更新
void Clay::Update(){ Move(); }

void Clay::Move()
{
    // 各飛行物は初期化時に決まった軌道・速度を使って移動する。
    for (int i = 0; i < Clay_Max; ++i)
    {
        if (IsDead_[i]) continue;

        float direction = 1.0f;
        switch (orbitType_[i])
        {
            case Right_Straight: // 右真直ぐ
            {
                position_[i].x += moveSpeed_[i] * direction;
                rotate_[i].z += direction * 0.5f;
                break;
            }
            case Left_Straight: // 左真直ぐ
            {
                position_[i].x += moveSpeed_[i] * -direction;
                rotate_[i].z += direction * 0.5f;
                break;
            }
            case Right_Curve:   // 右曲がり
            {
                position_[i].x += moveSpeed_[i] * direction;
                rotate_[i].z += direction * 0.5f;

                // 上下落下の処理
                if (OnDown_[i])
                    position_[i].y -= 0.05f;
                else
                    position_[i].y += 0.05f;
                break;
            }
            case Left_Curve:    // 左曲がり
            {
                position_[i].x += moveSpeed_[i] * -direction;
                rotate_[i].z += direction * 0.5f;

                // 上下落下の処理
                if (OnDown_[i])
                    position_[i].y -= 0.05f;
                else
                    position_[i].y += 0.05f;
                break;
            }
        }

        // 画面外へ出た飛行物は反対側から再登場
        if (position_[i].x > Field_Right) position_[i].x = Field_Left;
        if (position_[i].x < Field_Left) position_[i].x = Field_Right;

        // 上限に達したら下へ、下限に達したら上へ
        if (position_[i].y > Field_Up) {
            OnDown_[i] = true; // 降下中
            position_[i].y = Field_Up; // 上から下
        }
        if (position_[i].y < Field_Down) {
            OnDown_[i] = false; // 上昇
            position_[i].y = Field_Down; // 下から上
        }
    }
}

//描画
void Clay::Draw()
{
    // クレー表示
    for (int i = 0; i < ClayType_Max; i++)
    {
        // 各クレーが破壊されていなければ描画
        if (IsDead_[i]) continue;

        const int modelType = i; // 6体を6種類のモデル枠に対応
        if (hModel_[modelType] < 0) continue;

        transform_.position = position_[i]; // 位置
        transform_.rotate = rotate_[i];   // 回転
        transform_.scale = scale_[i];    // 拡大率

        Model::SetTransform(hModel_[modelType], transform_);
        Renderer::Draw(hModel_[modelType]);
    }

    // ImGui (デバック用)
    {
        //// ======= クレーの位置座標 =======
        //ImGui::Begin("Clay_position");
        //ImGui::InputFloat("pos.X1", &position_[0].x);
        //ImGui::InputFloat("pos.Y1", &position_[0].y);
        //ImGui::InputFloat("pos.Z1", &position_[0].z);
        //ImGui::InputFloat("pos.X2", &position_[1].x);
        //ImGui::InputFloat("pos.Y2", &position_[1].y);
        //ImGui::InputFloat("pos.Z2", &position_[1].z);
        //ImGui::InputFloat("pos.X3", &position_[2].x);
        //ImGui::InputFloat("pos.Y3", &position_[2].y);
        //ImGui::InputFloat("pos.Z3", &position_[2].z);
        //ImGui::End();
    }
}

void Clay::Release()
{
}

int Clay::FindOverlap(const XMFLOAT2& reticleNdc) const
{
    // レティクルの座標はImageに渡している画面座標（-1～1）として扱う。
    // クレー側は通常カメラのView * Projectionで同じNDC座標へ変換する。
    IVirtualCamera* camera = CameraSet::GetVirtualCamera(CameraSet::hNormalCamera);
    if (camera == nullptr)
        return -1;

    const XMMATRIX view = camera->GetViewMat();
    const XMMATRIX proj = camera->GetProjectionMat();
    const XMMATRIX viewproj = view * proj;

    // カメラの右方向・上方向をワールド空間で取得する。
    // カメラが回転していても、画面上の幅・高さを正しく見積もるため。
    const XMMATRIX inverseView = XMMatrixInverse(nullptr, view);
    const XMVECTOR cameraRight = XMVector3Normalize(
        XMVector3TransformNormal(XMVectorSet(1.0f, 0.0f, 0.0f, 0.0f), inverseView));
    const XMVECTOR cameraUp = XMVector3Normalize(
        XMVector3TransformNormal(XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f), inverseView));

    //const float hitSize = 0.05f;
    int   hitIndex = -1;
    float nearestDepth = FLT_MAX;

    for (int i = 0; i < Clay_Max; i++)
    {
        if (IsDead_[i]) continue;

        const XMVECTOR worldCenter = XMLoadFloat3(&position_[i]);
        const XMVECTOR viewCenter = XMVector3TransformCoord(worldCenter, view);
        const float depth = XMVectorGetZ(viewCenter);
        if (depth <= 0.0f) continue;

        const XMVECTOR projectedCenter =
            XMVector3TransformCoord(worldCenter, viewproj);

        XMFLOAT3 screenCenter;
        XMStoreFloat3(&screenCenter, projectedCenter);

        // Direct3DのNDC奥行き範囲外にあるクレーは判定しない。
        if (screenCenter.z < 0.0f || screenCenter.z > 1.0f) continue;

        // モデルのスケールから当たり判定半径を求める。
        // HitRange=5.0fなら、モデルスケールの半分を半径として扱う。
        const float modelScale = (std::max)({
            scale_[i].x, scale_[i].y, scale_[i].z
        });
        const float worldRadius = modelScale * 0.5f * (HitRange / 5.0f);
        if (worldRadius <= 0.0f) continue;

        const XMVECTOR rightEdge = XMVector3TransformCoord(
           XMVectorAdd(worldCenter, XMVectorScale(cameraRight, worldRadius)),
           viewproj);
        const XMVECTOR upEdge = XMVector3TransformCoord(
            XMVectorAdd(worldCenter, XMVectorScale(cameraUp, worldRadius)),
            viewproj);

        XMFLOAT3 screenRightEdge;
        XMFLOAT3 screenUpEdge;
        XMStoreFloat3(&screenRightEdge, rightEdge);
        XMStoreFloat3(&screenUpEdge, upEdge);

        const float radiusX = std::fabs(screenRightEdge.x - screenCenter.x);
        const float radiusY = std::fabs(screenUpEdge.y - screenCenter.y);

        // 極端に小さい値でのゼロ除算を防ぎ、わずかな余裕だけ加える。
        constexpr float HitToleranceNdc = 0.005f;
        const float safeRadiusX = (std::max)(radiusX + HitToleranceNdc, 0.0001f);
        const float safeRadiusY = (std::max)(radiusY + HitToleranceNdc, 0.0001f);

        // レティクル中心の確認
        const float dx = reticleNdc.x - screenCenter.x;
        const float dy = reticleNdc.y - screenCenter.y;
        const float normalizedDistance =
            (dx * dx) / (safeRadiusX * safeRadiusX) +
            (dy * dy) / (safeRadiusY * safeRadiusY);

        // レティクルのY座標は反転させず、そのまま比較する。
        // 反転側も許可すると、画面の反対側で誤命中するため。
        if (normalizedDistance <= 1.0f && depth < nearestDepth)
        {
            nearestDepth = depth;
            hitIndex = i;
        }
    }
    return hitIndex;
}

bool Clay::TryBreak(int player, const XMFLOAT2& reticleNdc)
{
    if (player < 0 || player >= PLAYER_NUM) return false;

    int hit = FindOverlap(reticleNdc);
    if (hit < 0) return false;

    // 命中したクレーを壊す
    IsDead_[hit] = true;

    // 合計スコアに加算
    TotalScore_[player] += Score_[hit];

    // 壊れたら音を出す
    if (hSound_[hit] >= 0)
        Audio::Play(hSound_[hit]);

    // 全部壊れたら自分を消す
    if (AllBroken())
        KillMe();

    return true;
}

bool Clay::AllBroken() const
{
    for (int i = 0; i < Clay_Max; i++)
    {
        if (!IsDead_[i]) return false;
    }
    return true;
}