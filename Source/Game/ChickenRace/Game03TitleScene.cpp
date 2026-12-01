#include "Game03TitleScene.hpp"

#include "SceneManager.hpp"
#include "Text.hpp"

#include "Input.hpp"
#include "Image.hpp"
#include "DeltaTime.hpp"

#include "BackGround.hpp"
#include "TitleLogo.hpp"
#include "TitleMessage.hpp"

namespace
{
    float timer{};
    float waitTimer{1.0f};
}

Game03TitleScene::Game03TitleScene(GameObject* _pParent) :
    GameObject(_pParent, "Game03TitleScene"),
    pSceneManager_(nullptr),
    isEnterSceneChange_(false),
    pTitleMessage_(nullptr)
{
}

void Game03TitleScene::Initialize()
{
    Instantiate<BackGround>(this);
    Instantiate<TitleLogo>(this);
    pTitleMessage_ = Instantiate<TitleMessage>(this);

    pSceneManager_ = FindObject<SceneManager>("SceneManager");

}

void Game03TitleScene::Update()
{
    waitTimer -= DeltaTime::DeltaTime();
    if (waitTimer < 0.f)
    {
        for (size_t i = 0; i < Input::MAX_PAD_NUM; i++)
        {
            if (Input::IsPadButtonDown(XINPUT_GAMEPAD_A, i) or
                Input::IsKeyDown(DIK_SPACE))
            {
                isEnterSceneChange_ = true;
                pTitleMessage_->ChangeScene() = true;
            }
        }

        if (isEnterSceneChange_)
        {
            timer += DeltaTime::DeltaTime();
            if (timer > 3.f)
            {
                pSceneManager_->ChangeScene(SceneManager::SceneID::PLAY_03);
            }   
        }   
    }
}

void Game03TitleScene::Draw()
{
}

void Game03TitleScene::Release()
{
    timer = 0;
    waitTimer = 1.0f;
}
