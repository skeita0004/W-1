#include "GeneralResultScene.hpp"
#include "WinCount.hpp"

#include <imgui.h>
#include <cstdio>
#include <array>

//コンストラクタ
GeneralResultScene::GeneralResultScene(GameObject* parent)
    : GameObject(parent, "GeneralResultScene")
{
}

//初期化
void GeneralResultScene::Initialize()
{
    text_.Initialize("Fonts/Rye-Regular.ttf", 42.0f);
}

//更新
void GeneralResultScene::Update()
{
}

//描画
void GeneralResultScene::Draw()
{
    const ImVec2 size = ImGui::GetIO().DisplaySize;

    text_.Draw(
        size.x * 0.5f - 180.0f,
        60.0f,
        "General Result"
    );

    const std::array<const char*, 4> playerNames = {
        "Player01", "Player02", "Player03", "Player04"
    };
    const std::array<int, 4> winCounts = {
        WinCount::player01.win,
        WinCount::player02.win,
        WinCount::player03.win,
        WinCount::player04.win
    };

    for (size_t i = 0; i < playerNames.size(); ++i)
    {
        const float x = (i % 2 == 0) ? 140.0f : size.x * 0.5f + 100.0f;
        const float y = (i < 2) ? 220.0f : 430.0f;
        char buffer[64]{};
        text_.Draw(x, y, playerNames[i]);
        sprintf_s(buffer, "Wins: %d", winCounts[i]);
        text_.Draw(x, y + 70.0f, buffer);
    }
}

//開放
void GeneralResultScene::Release()
{
    text_.Release();
}
