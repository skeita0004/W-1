#include "Stage.hpp"
#include "Model.hpp"
#include "csvReader.hpp"

#include "Fence.hpp"
#include "Rock.hpp"
#include "cactus1.hpp"
#include "cactus2.hpp"
#include "Tumbleweed.hpp"

#include "GoalBorder.h"


Stage::Stage(GameObject* parent)
	:GameObject(parent, "Stage"), hModel_(-1)
{
}

void Stage::Initialize()
{
    srand((unsigned int)time(nullptr));

	hModel_ = Model::Load("Model/HorseRace/floor.fbx");
	//assert(hModel_ >= 0);
	transform_.position = XMFLOAT3(0, 0, 0);
	transform_.scale = XMFLOAT3(2, 1, 2);

	horse_ = Instantiate<Horse>(GetParent());

    Instantiate<GoalBorder>(GetParent());

    for (int z = 0; z < lengthCount_; z++)
    {
        for (int x = 0; x < widthCount_; x++)
        {
            float posX = (x - (widthCount_ - 1) / 2.0f) * tileSize_;
            float posZ = z * tileSize_;

            floors.push_back(
                XMFLOAT3(posX, 0.0f, posZ)
            );
        }
    }

   

    CreateObstacleMap();
    CreateObstacles();

}

void Stage::Update()
{
    float horseZ = horse_->GetPosition().z;

    for (auto& obstacle : obs)
    {
        if (obstacle == nullptr)
            continue;

        float distanceZ =
            fabs(obstacle->GetPosition().z - horseZ);

        // 馬から1500以上離れていたら判定しない
        if (distanceZ > 1500.0f)
            continue;

        horse_->Collision(obstacle);
    }
}
void Stage::Draw()
{
    float horseZ = horse_->GetPosition().z;

    for (const auto& pos : floors)
    {
        // 馬から前後5500以上離れていたら描画しない
        if (fabs(pos.z - horseZ) > 5500.0f)
            continue;

        transform_.position = pos;
        Model::SetTransform(hModel_,transform_);

        Renderer::Draw(hModel_);
    }

}

void Stage::Release()
{
}


void Stage::CreateObstacleMap()
{
    for (int z = 0; z < 24; z++)
    {
        // 全マスをランダムな障害物にする
        for (int x = 0; x < 10; x++)
        {
            obstacleMap[z][x] = rand() % 4 + 1;
        }

        // 2～3個空ける
        int emptyCount = rand() % 2 + 2;

        for (int i = 0; i < emptyCount; i++)
        {
            int x;

            do
            {
                x = rand() % 10;
            } while (obstacleMap[z][x] == 0);

            obstacleMap[z][x] = 0;
        }
    }
}

void Stage::CreateObstacles()
{
    const float startX = -900.0f;
    const float startZ = 1000.0f;

    const float spaceX = 200.0f;
    const float spaceZ = 1000.0f;

    for (int z = 0; z < 24; z++)
    {
        for (int x = 0; x < 10; x++)
        {
            float posX = startX + x * spaceX;
            float posZ = startZ + z * spaceZ;

            switch (obstacleMap[z][x])
            {
                case 0:
                    // 何も生成しない
                    break;

                case 1:
                {
                    auto obj = Instantiate<Fence>(GetParent());
                    obj->SetHorse(horse_);
                    obj->SetPosition({posX, 0.0f, posZ});
                    break;
                }

                case 2:
                {
                    auto obj = Instantiate<Rock>(GetParent());
                    obj->SetHorse(horse_);
                    obj->SetPosition({posX, 0.0f, posZ});
                    break;
                }

                case 3:
                {
                    auto obj = Instantiate<cactus1>(GetParent());
                    obj->SetHorse(horse_);
                    obj->SetPosition({posX, 0.0f, posZ});
                    break;
                }

                case 4:
                {
                    auto obj = Instantiate<cactus2>(GetParent());
                    obj->SetHorse(horse_);
                    obj->SetPosition({posX, 0.0f, posZ});
                    break;
                }
            }
        }
    }
}
