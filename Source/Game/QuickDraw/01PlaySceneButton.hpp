#pragma once

#include "GuiButton.hpp"
#include "01GameTimer.hpp"
#include "ControllerTest.hpp"
#include "HeartBeat.hpp"
#include "QuickDrawRules.hpp"
#include <array>
#include <chrono>
#include <memory>
#include <string>
#include <FontText.hpp>
#include "Texture.hpp"

class PlaySceneButton
{
public:
    static constexpr int PLAYER_COUNT = 4;

    PlaySceneButton() = default;
    ~PlaySceneButton() = default;

    PlaySceneButton(const PlaySceneButton&) = delete;
    PlaySceneButton& operator=(const PlaySceneButton&) = delete;

    void Draw();
    void Update();
    void SetScreenSize(float screenWidth, float screenHeight);
    void Reset();
    QuickDrawRuleMode GetRuleMode() const
    {
        return ruleMode_;
    }
    void SetRuleMode(QuickDrawRuleMode mode);

    bool IsGameFinished() const
    {
        return gameFinished_;
    }
    bool ShouldPlayerFall(int playerIndex) const;
    int GetWinnerPlayer() const
    {
        return winnerPlayer_;
    }

    bool Initialize(
        float screenWidth,
        float screenHeight,
        FontText* font,
        FontText* japaneseFont,
        GameTimer* timer);

private:
    static constexpr int INITIAL_STOCK = 3;

    struct PlayerState
    {
        int stock = INITIAL_STOCK;
        bool pressed = false;
        bool falseStart = false;
        bool ready = false;
        bool lostStockThisRound = false;
        double pressTime = 0.0;
    };

    void OnStartButtonClicked();
    void OnStartClicked();
    void OnStopClicked(int playerIndex);
    void FinishRound();
    void UpdateButtonPositions();
    void UpdateVibration();
    void UpdateTimer();
    void UpdateInput();
    void DrawInterface();
    void DrawPlayerPanels();
    void DrawReadyPlayers();
    bool LoadUITextures();

    int GetAliveCount() const;
    bool AreAlivePlayersReady() const;

    float screenWidth_ = 800.0f;
    float screenHeight_ = 600.0f;
    FontText* font_ = nullptr;
    FontText* japaneseFont_ = nullptr;
    GameTimer* timer_ = nullptr;

    int buttonSeHandle_ = -1;
    int gunshotSeHandle_ = -1;
    int fallSeHandle_ = -1;
    int falseStartSeHandle_ = -1;
    int countdownSeHandle_ = -1;

    std::unique_ptr<GuiButton> startButton_;
    std::array<std::unique_ptr<GuiButton>, PLAYER_COUNT> stopButtons_{};
    std::array<PlayerState, PLAYER_COUNT> players_{};
    std::array<std::unique_ptr<Texture>, PLAYER_COUNT> playerIconTextures_{};
    std::unique_ptr<Texture> lifeAliveTexture_;
    std::unique_ptr<Texture> lifeLostTexture_;
    bool playerIconTextureLoaded_[PLAYER_COUNT]{};
    bool lifeTexturesLoaded_ = false;
    std::array<bool, PLAYER_COUNT> vibrationPending_{};
    std::array<std::chrono::steady_clock::time_point, PLAYER_COUNT> vibrationEndTime_{};

    bool hasResult_ = false;
    bool gameFinished_ = false;
    bool gameOver_ = false;
    QuickDrawRuleMode ruleMode_ = QuickDrawRuleMode::CombinedPenalty;
    bool roundFinishedThisFrame_ = false;
    int winnerPlayer_ = -1;
    std::string resultText_;
    std::chrono::steady_clock::time_point countdownStartTime_{};

    HeartBeat heartBeat_;
    ControllerTest controllerTest_;
};
