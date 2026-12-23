#include "ResultScene.hpp"
#include "Image.hpp"
#include "SceneManager.hpp"
#include "Timer.hpp"
#include "Input.hpp"

//コンストラクタ
ResultScene::ResultScene(GameObject* parent)
	: GameObject(parent, "ResultScene"), hPict_(-1)
{
}

//初期化
void ResultScene::Initialize()
{
	//画像データのロード
	hPict_ = Image::Load("Picture/HorseRace/ResultScreen.jpg");
	assert(hPict_ >= 0);
	Image::SetRect(hPict_, 0, 0, 1280, 720);

	pText_ = new Text();
	pText_->Initialize();
}

//更新
void ResultScene::Update()
{
	bool nextPressed = Input::IsKeyDown(DIK_SPACE) || Input::IsKeyDown(DIK_RETURN);
	for (size_t i = 0; i < 4; ++i)
		nextPressed = nextPressed || Input::IsPadButtonDown(XINPUT_GAMEPAD_A, i);

	if (nextPressed)
	{
		SceneManager* sceneManager = (SceneManager*)GetParent();
		sceneManager->ChangeScene(SceneManager::SceneID::GENERAL_RESULT);
	}
}

//描画
void ResultScene::Draw()
{
	Image::SetTransform(hPict_, transform_);
	Image::Draw(hPict_);

	pText_->Draw(512, 16, "ClearTime");
	pText_->Draw(512, 64, std::to_string(Timer::GetTime()).c_str());
	pText_->Draw(420, 640, "Press Space / Enter / A for general result");

}

//開放
void ResultScene::Release()
{
}
