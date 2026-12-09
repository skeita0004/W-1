#include "Stage.hpp"

#include "Player.hpp"

#include "BreakableBlock.hpp"
#include "UnbreakableBlock.hpp"
#include "Wall.hpp"

#include <cstdlib>
#include <ctime>

Stage::Stage(GameObject* parent)
    : GameObject(parent, "Stage"), hModel_(0), csv_(nullptr), rows_(0), columns_(0), mapSize_(100.0f)
{
}

Stage::~Stage() 
{
}

void Stage::Initialize()
{
    SetStageCsv();
    CreateStage();
}

void Stage::Update()
{
}

void Stage::Draw()
{
}

void Stage::Release()
{
}

void Stage::SetStageCsv()
{
    int stageNum = rand() % 3 + 1; // 1から3までのランダムなステージ番号を生成
    std::string csvFilePath = "Data/Stage0" + std::to_string(stageNum) + ".csv";
    csv_ = new CsvReader(csvFilePath);

    rows_ = csv_->GetLines();

    if (rows_ > 0)
    {
        columns_ = csv_->GetColumns(0);
    }
}

void Stage::CreateStage()
{
    if (csv_ == nullptr)
        return;

    for (int z = 0; z < rows_; z++)
    {
        for (int x = 0; x < csv_->GetColumns(z); x++)
        {
            int type = csv_->GetInt(z, x);

            XMFLOAT3 pos;
            pos.x = x * mapSize_;
            pos.y = 0.0f;
            pos.z = z * mapSize_;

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
            }
        }
    }
}