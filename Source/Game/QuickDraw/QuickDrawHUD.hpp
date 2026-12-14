#pragma once

#include "01GameTimer.hpp"
#include <array>
#include <chrono>
#include <memory>
#include <string>
#include <FontText.hpp>
#include "Texture.hpp"

struct QuickDrawHudPlayer
{
    int stock = 3;
    bool pressed = false;
    bool falseStart = false;
    bool ready = false;
    double pressTime = 0.0;
};

class QuickDrawHUD
{
public:
    static constexpr int PLAYER_COUNT = 4;

    bool Initialize(FontText* font, FontText* japaneseFont);
    void SetScreenSize(float screenWidth, float screenHeight);
    void Draw(
        const GameTimer& timer,
        const std::array<QuickDrawHudPlayer, PLAYER_COUNT>& players,
        bool gameFinished,
        bool gameOver,
        bool hasResult,
        const std::string& resultText,
        std::chrono::steady_clock::time_point countdownStartTime);

private:
    void DrawPlayerPanels(
        const std::array<QuickDrawHudPlayer, PLAYER_COUNT>& players,
        bool gameFinished);
    void DrawReadyPlayers(
        const std::array<QuickDrawHudPlayer, PLAYER_COUNT>& players,
        bool gameFinished,
        bool gameOver);

    float screenWidth_ = 800.0f;
    float screenHeight_ = 600.0f;
    FontText* font_ = nullptr;
    FontText* japaneseFont_ = nullptr;
    std::array<std::unique_ptr<Texture>, PLAYER_COUNT> playerIconTextures_{};
    std::unique_ptr<Texture> lifeAliveTexture_;
    std::unique_ptr<Texture> lifeLostTexture_;
    bool playerIconTextureLoaded_[PLAYER_COUNT]{};
    bool lifeTexturesLoaded_ = false;
};
