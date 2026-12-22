#pragma once
// Engine
#include "GameObject.hpp"
#include "FontText.hpp"

// Game
#include "Config.hpp"

//地面を管理するクラス
class Ground : public GameObject
{
public:
    //コンストラクタ
    Ground(GameObject* parent);

    //デストラクタ
    ~Ground();

    //初期化
    void Initialize() override;

    //更新
    void Update() override;

    //描画
    void Draw() override;

    //開放
    void Release() override;

    // クレーの最大数
    static constexpr int Diorama_Max = 5;

private:
    // 地面と他の背景オブジェクト
    enum Diorama
    {
        Ground_mod,      // 地面
        Fence,           // フェンス
        Cactus,          // サボテン
        Rock,            // 岩
        DioramaType_Max  // ジオラマの限界値
    };

    XMFLOAT3 position_[Diorama_Max]; // 位置
    XMFLOAT3 rotate_[Diorama_Max];   // 回転
    XMFLOAT3 scale_[Diorama_Max];    // 拡大率

    int hModel_[Diorama_Max];        // モデル番号
};