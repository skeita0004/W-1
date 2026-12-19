#include "Stage.hpp"

#include "Player.hpp"

#include "BreakableBlock.hpp"
#include "UnbreakableBlock.hpp"
#include "Wall.hpp"

#include <cstdlib>
#include <ctime>

#include <Windows.h>
#include <string>

Stage::Stage(GameObject* parent)
    : GameObject(parent, "Stage"), hModel_(0), csv_(nullptr), rows_(0), columns_(0), mapSize_(100.0f)
{
}

Stage::~Stage() 
{
}

void Stage::Initialize()
{
    hModel_ = Model::Load("Model/TPS/Floor.fbx");

    SetStageCsv();
    CreateStage();
}

void Stage::Update()
{
}

void Stage::Draw()
{
    Model::SetTransform(hModel_, transform_);
    Renderer::Draw(hModel_);
}

void Stage::Release()
{
}

void Stage::SetStageCsv()
{
    int stageNum = rand() % 3 + 1;
    std::string csvFilePath = "Data/Stage0" + std::to_string(stageNum) + ".csv";

    OutputDebugStringA(("Loading CSV: " + csvFilePath + "\n").c_str());

    csv_ = new CsvReader(csvFilePath);

    rows_ = csv_->GetLines();

    if (rows_ > 0)
    {
        columns_ = csv_->GetColumns(0);
    }

    OutputDebugStringA(("Rows: " + std::to_string(rows_) + "\n").c_str());
    OutputDebugStringA(("Columns: " + std::to_string(columns_) + "\n").c_str());
}

void Stage::CreateStage()
{
    if (csv_ == nullptr)
        return;

    OutputDebugStringA("CreateStage Start\n");

    int playerCount = 0;
    int  teamCount = 0;

    int rows = rows_;
    int columns = columns_;

    float startX = -(columns - 1) * mapSize_ / 2.0f;
    float startZ = -(rows - 1) * mapSize_ / 2.0f;

    for (int z = 0; z < rows; z++)
    {
        for (int x = 0; x < csv_->GetColumns(z); x++)
        {
            int type = csv_->GetInt(z, x);

            XMFLOAT3 pos;
            pos.x = startX + x * mapSize_;
            pos.y = 0.0f;
            pos.z = startZ + z * mapSize_;

            if (type != 0)
            {
                OutputDebugStringA(
                    ("Type: " + std::to_string(type) +
                     " X: " + std::to_string(pos.x) +
                     " Z: " + std::to_string(pos.z) + "\n").c_str()
                );
            }

            switch (type)
            {
                case 0:
                    break;

                case 1:
                {
                    auto block = Instantiate<UnbreakableBlock>(this);
                    block->SetPosition(pos);
                    break;
                }

                case 2:
                {
                    auto block = Instantiate<BreakableBlock>(this);
                    block->SetPosition(pos);
                    break;
                }

                case 3:
                {
                    auto wall = Instantiate<Wall>(this);
                    wall->SetPosition(pos);
                    break;
                }

                case 4:
                {
                    if (playerCount >= 4)
                        break;

                    auto player = Instantiate<Player>(this);
                    player->SetSpawnPos(pos);
                    player->SetPlayerID(playerCount++);

                    if (teamCount >= 2)
                        teamCount = 0;
                    player->SetTeamID(teamCount++);

                    break;
                }
            }
        }
    }

    OutputDebugStringA("CreateStage End\n");
}