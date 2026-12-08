// Engine
#include "Input.hpp"
#include "Image.hpp"
#include "Audio.hpp"
#include "SceneManager.hpp"
#include "CameraSet.hpp"
#include "FontText.hpp"

// Game
#include "BombGameScene.hpp"
#include "UI.hpp"
#include "Bomb.hpp"
#include "Ground.hpp"
#include "Player.hpp"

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
BombGameScene::BombGameScene(GameObject * parent)
    : GameObject(parent, "BombGameScene"),
    position_{Init_Pos}, // 位置
    rotate_  {Init_Rot}, // 回転
    scale_   {Init_Sca}, // 拡大率
    hSound_  {(-1)}, // サウンド読み込み
    hBackGround_(-1) // 背景画像
    //, ENEMY_NUM(5)
{
}

// 初期化
void BombGameScene::Initialize()
{
    // レティクルの画像のロード
    {
        hBackGround_
            = Image::Load("Image/BombGame/BG.jpg");

        assert(hBackGround_ >= 0);

        Image::SetRect(hBackGround_, 0, 0, 1280, 720);
    }

    // サウンドデータのロード
    {
        hSound_[Wind]
            = Audio::Load("Audio/BombGame/Wind.wav"); // 風の音

       // assert(hSound_[Wind] >= 0);
    }

    Instantiate<Player>(this);
    Instantiate<Bomb>(this);
    Instantiate<Ground>(this);
    Instantiate<UI>(this);

    textPlay_.Initialize("Fonts/Rye-Regular.ttf", 28.0f);
}

// 更新
void BombGameScene::Update()
{
    // SEを常時流す
    Audio::Play(hSound_[Wind]);
}

// 描画
void BombGameScene::Draw()
{
    // 背景画像の配置
    Image::SetTransform(hBackGround_, transform_);
    Image::Draw(hBackGround_);
}

// 開放
void BombGameScene::Release()
{
}