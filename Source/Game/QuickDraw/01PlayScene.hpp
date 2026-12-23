#pragma once
#include "GameObject.hpp"
#include "FontText.hpp"
#include "01GameTimer.hpp"
#include "01PlaySceneButton.hpp"
#include "Game01Player.hpp"
#include "QuickDrawSky.hpp"
#include "DebugCamera.hpp"
#include <array>

class SceneManager;

//プレイシーンを管理するクラス
class QuickDrawScene : public GameObject
{
	//const int ENEMY_NUM;	//敵の数
	FontText text_;		//テキスト描画用のオブジェクト
	FontText japaneseText_;	//日本語テキスト描画用のオブジェクト
	GameTimer timer_;
	int bgmHandle_ = -1;
	PlaySceneButton playSceneButton_;
	DebugCamera debugCamera_;
	SceneManager* sceneManager_ = nullptr;
	bool winnerRecorded_ = false;
	bool debugCameraEnabled_ = false;
	bool debugCameraToggleRequested_ = false;
	bool resetDebugWindowThisFrame_ = false;
public:
	//コンストラクタ
	//引数：parent  親オブジェクト（SceneManager）
	QuickDrawScene(GameObject* parent);

	//初期化
	void Initialize() override;

	//更新
	void Update() override;

	//描画
	void Draw() override;

	//開放
	void Release() override;

private:
	std::array<Game01Player*, PlaySceneButton::PLAYER_COUNT> players_{};
    QuickDrawSky* sky_ = nullptr;//背景
};
