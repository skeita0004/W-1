// Engine
#include "Input.hpp"
#include "Image.hpp"
#include "Audio.hpp"
#include "SceneManager.hpp"
#include "CameraSet.hpp"
#include "FontText.hpp"

// Game
#include "ClayGameScene.hpp"
#include "Reticle.hpp"
#include "UI.hpp"
#include "Gun.hpp"
#include "Clay.hpp"
#include "Ground.hpp"

// その他
#include <DirectXMath.h>
#include "imgui.h"

using namespace DirectX;
using namespace Config;
using namespace std;

namespace
{
    const int str_num = 64;

    // UIの初期値(一応あると楽だからここに)
    const XMFLOAT3 Init_Pos // 位置
        = {0.0f,0.0f,0.0f};
    const XMFLOAT3 Init_Rot // 回転
        = {0.0f,0.0f,0.0f};
    const XMFLOAT3 Init_Sca // 拡大率
        = {1.0f,1.0f,1.0f};
}

// コンストラクタ
ClayGameScene::ClayGameScene(GameObject * parent)
    : GameObject(parent, "ClayGameScene"),
    position_{ 0.0f,0.0f,0.0f }, // 位置
    rotate_  { 0.0f,0.0f,0.0f }, // 回転
    scale_   { 0.0f,0.0f,0.0f }, // 拡大率
    hSound_  {(-1)}, // サウンド読み込み
    hBackGround_(-1) // 背景画像
    //, ENEMY_NUM(5)
{
}

// 初期化
void ClayGameScene::Initialize()
{
    // レティクルの画像のロード
    {
        hBackGround_
            = Image::Load("Image/ClayShooting/BG.jpg");

        assert(hBackGround_ >= 0);

        Image::SetRect(hBackGround_, 0, 0, 1280, 720);
    }

    // サウンドデータのロード
    {
        hSound_[Wind]
            = Audio::Load("Audio/ClayShooting/Wind.wav"); // 風の音

       // assert(hSound_[Wind] >= 0);
    }

    Instantiate<Ground>(this);
    Instantiate<Clay>(this);
    Instantiate<Reticle>(this);
    Instantiate<Gun>(this);
    Instantiate<UI>(this);

    textPlay_.Initialize("Fonts/Rye-Regular.ttf", 28.0f);
}

// 更新
void ClayGameScene::Update()
{
    // SEを常時流す
    Audio::Play(hSound_[Wind]);
}

// 描画
void ClayGameScene::Draw()
{
    // 背景画像の配置
    Image::SetTransform(hBackGround_, transform_);
    Image::Draw(hBackGround_);
}

// 開放
void ClayGameScene::Release()
{
}