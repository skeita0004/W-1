#include "ResultScene.hpp"
#include "Image.hpp"
#include "SceneManager.hpp"
#include "DeltaTime.hpp"
#include "Timer.hpp"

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
	static float dt;
	dt += DeltaTime::DeltaTime();
	if (dt >= 3.0f)
	{
		// シーンを切り替える
		SceneManager* sceneManager = (SceneManager*)GetParent();
		sceneManager->ChangeScene(SceneManager::SceneID::PLAY);
	}
}

//描画
void ResultScene::Draw()
{
	Image::SetTransform(hPict_, transform_);
	Image::Draw(hPict_);

	pText_->Draw(512, 16, "ClearTime");
	pText_->Draw(512, 64, std::to_string(Timer::GetTime()).c_str());

}

//開放
void ResultScene::Release()
{
}