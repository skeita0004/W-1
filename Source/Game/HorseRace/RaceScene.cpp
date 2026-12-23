#include "RaceScene.hpp"
#include "Audio.hpp"
#include "Stage.hpp"
#include "Image.hpp"
#include "SceneManager.hpp"
#include "WinCount.hpp"

#include "SpeedLine.hpp"
#include "Timer.hpp"

RaceScene::RaceScene(GameObject* parent)
	:GameObject(parent, "RaceScene"), hImage_(-1), hImageS_(-1), hBgm_(-1),
	 horse(nullptr), speedLine_(nullptr), winnerRecorded_(false)
{
}

void RaceScene::Initialize()
{
	hImage_ = Image::Load("Picture/HorseRace/yuuhi.jpg");
	//hImageS_ = Image::Load("Picture/HorseRace/SpeedLine.png");
	hBgm_ = Audio::Load("Audio/HorseRace/HorseBgm.wav");

	Instantiate<Stage>(this);
    Instantiate<Timer>(this);

	speedLine_ = Instantiate<SpeedLine>(this);
	speedLine_->DisableDraw();

	horse = (Horse*)FindChildObject("Horse");
}

void RaceScene::Update()
{
	Audio::Play(hBgm_);
	
	if (horse == nullptr)
		return;

	

	XMFLOAT3 pPos = horse->GetPosition();
	if (pPos.z >= 25000.0f)
	{
		if (!winnerRecorded_)
		{
			WinCount::Win(0);
			winnerRecorded_ = true;
		}
		SceneManager* sceneManager = (SceneManager*)GetParent();
		sceneManager->ChangeScene(SceneManager::SceneID::RESULT);
	}

	if (horse->GetSpeed() <= 8.0f)
	{
		speedLine_->DisableDraw();
	}
}

void RaceScene::Draw()
{
	if (horse->GetSpeed() >= 9.9f)
	{
		speedLine_->EnableDraw();
	}

	//Image::SetTransform(hImage_, transform_);
	//Image::Draw(hImage_);
}

void RaceScene::Release()
{
}
