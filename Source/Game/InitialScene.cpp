#include "InitialScene.hpp"

#include "Input.hpp"

#include "Network.hpp"

#include "SceneManager.hpp"

InitialScene::InitialScene(GameObject* _pParent) : 
    GameObject(_pParent, "InitialScene"),
    hModel_(-1),
    pText_()
{
}

void InitialScene::Initialize()
{
    pSceneManager_ = FindObject<SceneManager>("SceneManager");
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

    if (Network::GetSlots().size() == Network::MAX_CLIENT_NUM)
    {
        pSceneManager_->ChangeScene(SceneManager::SceneID::TEST);
    }
}

void InitialScene::Draw()
{
    if (not(Network::IsInitialized()))
    {
        pText_->Draw(10, 16, "Role : ");
        pText_->Draw(10, 64, "  Server : S key");
        pText_->Draw(10, 96, "  Client : C key");
    }
    else
    {
        pText_->Draw(10, 16, "State :");
        switch (Network::GetRole())
        {
            case NetworkRole::SERVER:
                pText_->Draw(10, 64, "Connected user :");
                for (int i = 0; i < Network::GetSlots().size(); i++)
                {
                    if (Network::GetSlots().empty())
                    {
                        break;
                    }

                    auto roster{Network::GetSlots().at(i)};
                    std::string clients{std::format("ID : {}, ", roster.slotID) +
                                                    roster.GetStringFormatIPAddress()};
                    pText_->Draw(10, 96 + 32 * i, clients.c_str());
                }
                break;
            case NetworkRole::CLIENT:
                pText_->Draw(10, 64, "Connected server :");
                pText_->Draw(10, 96, Network::GetServerAddress().c_str());
                break;
        }
    }
}

void InitialScene::Release()
{
}
