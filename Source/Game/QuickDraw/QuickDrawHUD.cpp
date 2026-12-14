#include "QuickDrawHUD.hpp"
#include <imgui.h>
#include <algorithm>
#include <cstdio>
#include <cstdint>

namespace
{
    constexpr int INITIAL_STOCK = 3;
    constexpr int BUTTON_HEIGHT = 56;
    constexpr int SCREEN_MARGIN = 24;
    constexpr float PANEL_ICON_SIZE = 40.0f;
    constexpr float HEART_SIZE = 32.0f;
    constexpr float HEART_GAP = 3.0f;
    constexpr float PANEL_MARGIN_X = 14.0f;

    //プレイヤーのUIをはSTOPボタンとかぶんないようにする
    constexpr float PANEL_MARGIN_TOP = BUTTON_HEIGHT + SCREEN_MARGIN + 8.0f;
    constexpr float PANEL_MARGIN_BOTTOM = BUTTON_HEIGHT + SCREEN_MARGIN + 8.0f;
    constexpr float READY_ICON_SIZE = 38.0f;
    constexpr float READY_ROW_HEIGHT = 42.0f;

    ImTextureRef ToImTextureRef(ID3D11ShaderResourceView* srv)
    {
        return ImTextureRef(static_cast<ImTextureID>(reinterpret_cast<std::uintptr_t>(srv)));
    }
}

bool QuickDrawHUD::Initialize(FontText* font, FontText* japaneseFont)
{
    if (!font || !japaneseFont)
        return false;

    font_ = font;
    japaneseFont_ = japaneseFont;

    const std::array<const char*, PLAYER_COUNT> iconPaths = {
        "Picture/QuickDraw/UI_P1.png",
        "Picture/QuickDraw/UI_P2.png",
        "Picture/QuickDraw/UI_P3.png",
        "Picture/QuickDraw/UI_P4.png"
    };

    for (int i = 0; i < PLAYER_COUNT; ++i)
    {
        playerIconTextures_[i] = std::make_unique<Texture>();
        const HRESULT result = playerIconTextures_[i]->Load(iconPaths[i]);
        playerIconTextureLoaded_[i] =
            SUCCEEDED(result) && playerIconTextures_[i]->GetSRV() != nullptr;

        if (!playerIconTextureLoaded_[i])
            playerIconTextures_[i].reset();
    }

    lifeAliveTexture_ = std::make_unique<Texture>();
    const HRESULT aliveResult = lifeAliveTexture_->Load("Picture/QuickDraw/UI_Life_01.png");
    lifeLostTexture_ = std::make_unique<Texture>();
    const HRESULT lostResult = lifeLostTexture_->Load("Picture/QuickDraw/UI_Life_00.png");
    lifeTexturesLoaded_ =
        SUCCEEDED(aliveResult) && lifeAliveTexture_->GetSRV() != nullptr &&
        SUCCEEDED(lostResult) && lifeLostTexture_->GetSRV() != nullptr;

    if (!lifeTexturesLoaded_)
    {
        lifeAliveTexture_.reset();
        lifeLostTexture_.reset();
    }

    return lifeTexturesLoaded_;
}

void QuickDrawHUD::SetScreenSize(float screenWidth, float screenHeight)
{
    screenWidth_ = (std::max)(1.0f, screenWidth);
    screenHeight_ = (std::max)(1.0f, screenHeight);
}

void QuickDrawHUD::Draw(
    const GameTimer& timer,
    const std::array<QuickDrawHudPlayer, PLAYER_COUNT>& players,
    bool gameFinished,
    bool gameOver,
    bool hasResult,
    const std::string& resultText,
    std::chrono::steady_clock::time_point countdownStartTime)
{
    if (!font_ || !japaneseFont_ || !ImGui::GetCurrentContext())
        return;

    //プレイヤー情報やラウンド結果を画面に描画する
    char buffer[96]{};
    const float resultY = screenHeight_ * 0.5f - 40.0f;

    if (timer.GetTargetSeconds() > 0)
    {
        std::snprintf(buffer, sizeof(buffer), "TARGET: %d", timer.GetTargetSeconds());
        font_->Draw(screenWidth_ * 0.5f - 100.0f, 20.0f, buffer, 0xFFFFFFFF);
    }

    if (timer.IsWaiting())
    {
        const double waitElapsed = std::chrono::duration<double>(
            std::chrono::steady_clock::now() - countdownStartTime).count();
        constexpr double FADE_START = 3.0;
        constexpr double FADE_END = 5.0;
        const double opacity = waitElapsed <= FADE_START
            ? 1.0
            : (std::max)(0.0, 1.0 - (waitElapsed - FADE_START) / (FADE_END - FADE_START));
        const unsigned int alpha = static_cast<unsigned int>(opacity * 255.0);
        const unsigned int messageColor = (alpha << 24) | 0x00FFFFFF;

        std::snprintf(buffer, sizeof(buffer), "Target: %d seconds", timer.GetTargetSeconds());
        japaneseFont_->Draw(
            screenWidth_ * 0.5f - 160.0f,
            screenHeight_ * 0.5f - 100.0f,
            buffer,
            messageColor);
        japaneseFont_->Draw(
            screenWidth_ * 0.5f - 270.0f,
            screenHeight_ * 0.5f - 45.0f,
            "Press Xbox (A) STOP!",
            messageColor);
    }

    if (timer.GetTargetSeconds() > 0 &&
        (timer.IsRunning() || (gameFinished && timer.IsStopped())))
    {
        const double elapsed = timer.GetElapsedSeconds();
        constexpr double FADE_SECONDS = 5.0;
        const double opacity = (std::max)(0.0, 1.0 - elapsed / FADE_SECONDS);
        const unsigned int alpha = static_cast<unsigned int>(opacity * 255.0);
        std::snprintf(buffer, sizeof(buffer), "%05.2f", elapsed);
        font_->Draw(
            screenWidth_ * 0.5f - 45.0f,
            65.0f,
            buffer,
            (alpha << 24) | 0x00FFFFFF);
    }

    DrawPlayerPanels(players, gameFinished);
    DrawReadyPlayers(players, gameFinished, gameOver);

    if (hasResult)
    {
        font_->Draw(
            screenWidth_ * 0.5f - 250.0f,
            resultY,
            resultText.c_str(),
            0xFFFFFFFF);

        if (!gameOver)
        {
            font_->Draw(
                screenWidth_ * 0.5f - 155.0f,
                resultY + 40.0f,
                "Push (A) NEXT ROUND",
                0xFFFFFFFF);
        }
        else
        {
            font_->Draw(
                screenWidth_ * 0.5f - 155.0f,
                resultY + 40.0f,
                "THE END",
                0xFFFFFFFF);
        }
    }
}

void QuickDrawHUD::DrawPlayerPanels(
    const std::array<QuickDrawHudPlayer, PLAYER_COUNT>& players,
    bool gameFinished)
{
    ImGuiViewport* viewport = ImGui::GetMainViewport();
    ImDrawList* drawList = ImGui::GetForegroundDrawList(viewport);
    const float panelWidth = PANEL_ICON_SIZE + 10.0f +
        INITIAL_STOCK * HEART_SIZE + (INITIAL_STOCK - 1) * HEART_GAP;
    const float panelHeight = PANEL_ICON_SIZE;

    for (int i = 0; i < PLAYER_COUNT; ++i)
    {
        const bool rightSide = i == 1 || i == 3;
        const bool upperSide = i == 0 || i == 1;
        const float x = rightSide
            ? screenWidth_ - panelWidth - PANEL_MARGIN_X
            : PANEL_MARGIN_X;
        const float y = upperSide
            ? PANEL_MARGIN_TOP
            : screenHeight_ - panelHeight - PANEL_MARGIN_BOTTOM;
        float cursorX = x;
        const float cursorY = y;

        if (playerIconTextureLoaded_[i] && playerIconTextures_[i])
        {
            drawList->AddImage(
                ToImTextureRef(playerIconTextures_[i]->GetSRV()),
                ImVec2(viewport->Pos.x + cursorX, viewport->Pos.y + cursorY),
                ImVec2(viewport->Pos.x + cursorX + PANEL_ICON_SIZE,
                    viewport->Pos.y + cursorY + PANEL_ICON_SIZE));
        }
        else
        {
            char playerLabel[8]{};
            std::snprintf(playerLabel, sizeof(playerLabel), "P%d", i + 1);
            drawList->AddText(
                ImVec2(viewport->Pos.x + cursorX, viewport->Pos.y + cursorY + 8.0f),
                IM_COL32(255, 255, 255, 255),
                playerLabel);
        }

        cursorX += PANEL_ICON_SIZE + 10.0f;

        if (lifeTexturesLoaded_ && lifeAliveTexture_ && lifeLostTexture_)
        {
            for (int stockIndex = 0; stockIndex < INITIAL_STOCK; ++stockIndex)
            {
                Texture* texture = stockIndex < players[i].stock
                    ? lifeAliveTexture_.get()
                    : lifeLostTexture_.get();
                if (texture && texture->GetSRV())
                {
                    drawList->AddImage(
                        ToImTextureRef(texture->GetSRV()),
                        ImVec2(viewport->Pos.x + cursorX, viewport->Pos.y + cursorY + 4.0f),
                        ImVec2(viewport->Pos.x + cursorX + HEART_SIZE,
                            viewport->Pos.y + cursorY + 4.0f + HEART_SIZE));
                }
                cursorX += HEART_SIZE + HEART_GAP;
            }
        }
        else
        {
            char stockText[24]{};
            std::snprintf(stockText, sizeof(stockText), "STOCK: %d", players[i].stock);
            drawList->AddText(
                ImVec2(viewport->Pos.x + cursorX, viewport->Pos.y + cursorY + 10.0f),
                players[i].stock > 0
                    ? IM_COL32(255, 255, 255, 255)
                    : IM_COL32(150, 150, 150, 255),
                stockText);
        }

        //プレイヤーの入力時間はパネルのしたに表示する
        //全生存プレイヤーの入力が完了してラウンド結果が確定するまで、押下時間は表示しない
        if (gameFinished && players[i].pressed)
        {
            char timeText[24]{};
            std::snprintf(timeText, sizeof(timeText), "%.2f", players[i].pressTime);
            const ImU32 color = players[i].falseStart
                ? IM_COL32(255, 80, 80, 255)//フライングはあか
                : IM_COL32(255, 255, 255, 255);//普通は白
            drawList->AddText(
                ImVec2(viewport->Pos.x + x + 2.0f,
                    viewport->Pos.y + y + panelHeight + 2.0f),
                color,
                timeText);
        }
        else if (players[i].stock <= 0)
        {
            drawList->AddText(
                ImVec2(viewport->Pos.x + x + 2.0f,
                    viewport->Pos.y + y + panelHeight + 2.0f),
                IM_COL32(255, 80, 80, 255),
                "OUT");
        }
    }
}

void QuickDrawHUD::DrawReadyPlayers(
    const std::array<QuickDrawHudPlayer, PLAYER_COUNT>& players,
    bool gameFinished,
    bool gameOver)
{
    if (!gameFinished || gameOver)
        return;

    ImGuiViewport* viewport = ImGui::GetMainViewport();
    ImDrawList* drawList = ImGui::GetForegroundDrawList(viewport);
    int aliveCount = 0;
    for (const auto& player : players)
    {
        if (player.stock > 0)
            ++aliveCount;
    }
    if (aliveCount <= 0)
        return;

    //NEXTボタンの下に入力待ち一覧を配置し、ボタンや結果表示と重ならんようにする
    const float startY = screenHeight_ * 0.5f + 150.0f;
    const float iconX = screenWidth_ * 0.5f - 58.0f;
    const float textX = iconX + READY_ICON_SIZE + 14.0f;
    int row = 0;

    for (int i = 0; i < PLAYER_COUNT; ++i)
    {
        if (players[i].stock <= 0)
            continue;

        const float y = startY + row * READY_ROW_HEIGHT;
        if (playerIconTextureLoaded_[i] && playerIconTextures_[i])
        {
            drawList->AddImage(
                ToImTextureRef(playerIconTextures_[i]->GetSRV()),
                ImVec2(viewport->Pos.x + iconX, viewport->Pos.y + y),
                ImVec2(viewport->Pos.x + iconX + READY_ICON_SIZE,
                    viewport->Pos.y + y + READY_ICON_SIZE));
        }
        else
        {
            char playerLabel[8]{};
            std::snprintf(playerLabel, sizeof(playerLabel), "P%d", i + 1);
            drawList->AddText(
                ImVec2(viewport->Pos.x + iconX, viewport->Pos.y + y + 8.0f),
                IM_COL32(255, 255, 255, 255),
                playerLabel);
        }

        drawList->AddText(
            ImVec2(viewport->Pos.x + textX, viewport->Pos.y + y + 1.0f),
            players[i].ready
                ? IM_COL32(100, 255, 100, 255)
                : IM_COL32(255, 255, 255, 255),
            players[i].ready ? "OK!" : "WAIT");
        ++row;
    }
}
