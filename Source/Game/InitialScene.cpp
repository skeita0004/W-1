#include "InitialScene.hpp"

#include "Input.hpp"

#include "Network.hpp"

InitialScene::InitialScene(GameObject* _pParent) : 
    GameObject(_pParent, "InitialScene"),
    hModel_(-1),
    pText_()
{
}

void InitialScene::Initialize()
{
    pText_ = new Text();
    pText_->Initialize();
}

void InitialScene::Update()
{
    // 役割決め
    if (not(Network::IsInitialized()))
    {
        if (Input::IsKeyDown(DIK_S))
        {
            Network::Initialize(NetworkRole::SERVER);
        }
        else if (Input::IsKeyDown(DIK_C))
        {
            Network::Initialize(NetworkRole::CLIENT);
        }
        return;
    }   

    switch (Network::GetRole())
    {
        case NetworkRole::NONE:
            break;

        case NetworkRole::SERVER:
            // 接続待機
            break;

        case NetworkRole::CLIENT:
            // 接続
            break;
    }

}

void InitialScene::Draw()
{
    if (not(Network::IsInitialized()))
    {
        pText_->Draw(10, 10, "Role : ");
        pText_->Draw(10, 40, "Server : S key");
        pText_->Draw(10, 80, "Client : C key");
    }


}

void InitialScene::Release()
{
}
