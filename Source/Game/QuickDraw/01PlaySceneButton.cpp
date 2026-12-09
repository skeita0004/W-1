#include "01PlaySceneButton.hpp"
#include "Audio.hpp"
#include "Input.hpp"
#include <imgui.h>
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <random>

namespace
{
    constexpr int BUTTON_WIDTH = 180;
    constexpr int BUTTON_HEIGHT = 56;
    constexpr int SCREEN_MARGIN = 24;
}

//初期化
bool PlaySceneButton::Initialize(
    float screenWidth,
    float screenHeight,
    FontText* font,
    FontText* japaneseFont,
    GameTimer* timer)
{
    if (!font || !japaneseFont || !timer)
        return false;

    font_ = font;
    japaneseFont_ = japaneseFont;
    timer_ = timer;

    buttonSeHandle_ = Audio::Load("Audio/QuickDraw/Game01Se04.mp3", false, PLAYER_COUNT);
    gunshotSeHandle_ = Audio::Load("Audio/QuickDraw/Game01Se00.mp3");
    fallSeHandle_ = Audio::Load("Audio/QuickDraw/Game01Se02.mp3");
    falseStartSeHandle_ = Audio::Load("Audio/QuickDraw/Game01Se06.mp3", false, PLAYER_COUNT);
    countdownSeHandle_ = Audio::Load("Audio/QuickDraw/Game01Se07.mp3");

    startButton_.reset(new GuiButton(0, 0, BUTTON_WIDTH, BUTTON_HEIGHT, "START"));
    startButton_->SetDescription("Start the round (Space / Enter)");
    startButton_->onClick = [this]() { OnStartButtonClicked(); };

    for (int i = 0; i < PLAYER_COUNT; ++i)
    {
        stopButtons_[i].reset(new GuiButton(0, 0, BUTTON_WIDTH, BUTTON_HEIGHT, "STOP"));
        stopButtons_[i]->SetDescription(
            "P" + std::to_string(i + 1) + " Stop (" + std::to_string(i + 1) + " / Pad A)");
        stopButtons_[i]->onClick = [this, i]() { OnStopClicked(i); };
    }

    SetScreenSize(screenWidth, screenHeight);
    Reset();
    return true;
}

void PlaySceneButton::SetScreenSize(float screenWidth, float screenHeight)
{
    screenWidth_ = (std::max)(1.0f, screenWidth);
    screenHeight_ = (std::max)(1.0f, screenHeight);
    UpdateButtonPositions();
}

void PlaySceneButton::UpdateButtonPositions()
{
    if (startButton_)
    {
        startButton_->SetPosition(
            (static_cast<int>(screenWidth_) - BUTTON_WIDTH) / 2,
            static_cast<int>(screenHeight_ * 0.5f + 80.0f));
        startButton_->SetSize(BUTTON_WIDTH, BUTTON_HEIGHT);
    }

    for (int i = 0; i < PLAYER_COUNT; ++i)
    {
        if (!stopButtons_[i])
            continue;

        const bool rightSide = i == 1 || i == 3;
        const bool upperSide = i == 0 || i == 1;
        const int x = rightSide
            ? (std::max)(0, static_cast<int>(screenWidth_) - BUTTON_WIDTH - SCREEN_MARGIN)
            : SCREEN_MARGIN;
        const int y = upperSide
            ? SCREEN_MARGIN
            : (std::max)(0, static_cast<int>(screenHeight_) - BUTTON_HEIGHT - SCREEN_MARGIN);

        stopButtons_[i]->SetPosition(x, y);
        stopButtons_[i]->SetSize(BUTTON_WIDTH, BUTTON_HEIGHT);
    }
}

//ゲーム全体の状態を初期状態に戻す
void PlaySceneButton::Reset()
{
    if (timer_)
        timer_->Reset();

    for (auto& player : players_)
    {
        player.stock = INITIAL_STOCK;
        player.pressed = false;
        player.falseStart = false;
        player.ready = false;
        player.lostStockThisRound = false;
        player.pressTime = 0.0;
    }

    vibrationPending_.fill(false);
    heartBeat_.Stop();
    for (int i = 0; i < PLAYER_COUNT; ++i)
        Input::SetPadVibration(0, 0, i);
    hasResult_ = false;
    gameFinished_ = false;
    gameOver_ = false;
    roundFinishedThisFrame_ = false;
    winnerPlayer_ = -1;
    resultText_.clear();

    if (startButton_)
    {
        startButton_->SetText("START");
        startButton_->SetActive(true);
    }

    for (auto& button : stopButtons_)
    {
        if (button)
            button->SetActive(false);
    }
}

void PlaySceneButton::SetRuleMode(QuickDrawRuleMode mode)
{
    if (ruleMode_ == mode)
        return;

    ruleMode_ = mode;
    Reset();
}

//プレイヤーが倒れているべきかを判定
bool PlaySceneButton::ShouldPlayerFall(int playerIndex) const
{
    //不正なプレイヤー番号は対象外
    if (playerIndex < 0 || playerIndex >= PLAYER_COUNT)
        return false;

    const auto& player = players_[playerIndex];

    //ストック0のプレイヤーは、次のラウンド以降も倒れたままにする
    if (player.stock <= 0)
        return true;

    //今回のラウンドでストックを失ったプレイヤーは、結果確定後に倒す
    return gameFinished_ && player.lostStockThisRound;
}

int PlaySceneButton::GetAliveCount() const
{
    int aliveCount = 0;
    for (const auto& player : players_)
    {
        if (player.stock > 0)
            ++aliveCount;
    }
    return aliveCount;
}

bool PlaySceneButton::AreAlivePlayersReady() const
{
    bool hasAlivePlayer = false;
    for (const auto& player : players_)
    {
        if (player.stock <= 0)
            continue;

        hasAlivePlayer = true;
        if (!player.ready)
            return false;
    }
    return hasAlivePlayer;
}

//スタートボタン押下時の処理
void PlaySceneButton::OnStartButtonClicked()
{
    if (gameOver_)
    {
        Reset();
    }
    else if (gameFinished_)
    {
        for (auto& player : players_)
        {
            if (player.stock > 0)
                player.ready = true;
        }
    }

    OnStartClicked();
}

//次らウンドを開始する
void PlaySceneButton::OnStartClicked()
{
    if (!timer_ || timer_->IsWaiting() || timer_->IsRunning())
        return;

    if (gameFinished_ && !AreAlivePlayersReady())
        return;

    if (GetAliveCount() <= 1)
        return;

    if (startButton_ && startButton_->IsActive())
        Audio::Play(buttonSeHandle_);

    //生存しているプレイヤーだけ次ラウンド用に状態を初期化
    //敗退者は状態を維持し、倒れたままにする
    for (auto& player : players_)
    {
        if (player.stock <= 0)
            continue;

        player.pressed = false;
        player.falseStart = false;
        player.ready = false;
        player.lostStockThisRound = false;
        player.pressTime = 0.0;
    }

    hasResult_ = false;
    gameFinished_ = false;
    roundFinishedThisFrame_ = false;
    winnerPlayer_ = -1;
    resultText_.clear();

    static std::mt19937 randomEngine((std::random_device())());
    std::uniform_int_distribution<int> targetDistribution(10, 15);
    timer_->Start(targetDistribution(randomEngine));
    countdownStartTime_ = std::chrono::steady_clock::now();

    if (startButton_)
        startButton_->SetActive(false);

    for (int i = 0; i < PLAYER_COUNT; ++i)
    {
        if (stopButtons_[i])
            stopButtons_[i]->SetActive(players_[i].stock > 0);
    }
}

//プレイヤーの停止入力を受付る
void PlaySceneButton::OnStopClicked(int playerIndex)
{
    if (playerIndex < 0 || playerIndex >= PLAYER_COUNT)
        return;

    GuiButton* pressedButton = stopButtons_[playerIndex].get();
    auto& player = players_[playerIndex];
    if (!pressedButton || !pressedButton->IsActive() || player.pressed || player.stock <= 0)
        return;

    Audio::Play(buttonSeHandle_);
    Input::SetPadVibration(50000, 50000, playerIndex);
    vibrationPending_[playerIndex] = true;
    vibrationEndTime_[playerIndex] =
        std::chrono::steady_clock::now() + std::chrono::milliseconds(150);

    if (!timer_ || !timer_->IsRunning() || gameFinished_)
        return;

    const double elapsed = timer_->GetElapsedSeconds();
    const double target = static_cast<double>(timer_->GetTargetSeconds());
    player.pressed = true;
    player.pressTime = elapsed;

    //フライングでも時計は止めず、生存者全員の入力を待つ
    if (elapsed < target)
    {
        player.falseStart = true;
        Audio::Play(falseStartSeHandle_);
    }

    pressedButton->SetActive(false);
    FinishRound();
}

//全員の入力が揃った時点でラウンド結果を確定する
void PlaySceneButton::FinishRound()
{
    //生存者全員の入力が揃うまで結果を確定しない
    for (const auto& player : players_)
    {
        if (player.stock > 0 && !player.pressed)
            return;
    }

    //ラウンド終了時にタイマーとハートビートを停止
    timer_->Stop();
    heartBeat_.Stop();

    hasResult_ = true;
    gameFinished_ = true;
    roundFinishedThisFrame_ = true;

    std::array<bool, PLAYER_COUNT> alive{};
    std::array<bool, PLAYER_COUNT> falseStarts{};
    std::array<double, PLAYER_COUNT> pressTimes{};
    for (int i = 0; i < PLAYER_COUNT; ++i)
    {
        alive[i] = players_[i].stock > 0;
        falseStarts[i] = players_[i].falseStart;
        pressTimes[i] = players_[i].pressTime;
    }

    const auto resolution = QuickDrawRules::Resolve(ruleMode_, alive, falseStarts, pressTimes);
    winnerPlayer_ = resolution.winnerPlayer;
    bool anyStockLoss = false;
    bool firstLoss = true;
    for (int i = 0; i < PLAYER_COUNT; ++i)
    {
        auto& player = players_[i];
        const int loss = resolution.stockLoss[i];
        if (loss <= 0)
            continue;

        //ストックを減らし、今回のラウンドで敗北したことを記録
        player.stock = (std::max)(0, player.stock - loss);
        player.lostStockThisRound = true;
        anyStockLoss = true;
        if (!firstLoss)
            resultText_ += ", ";
        resultText_ += "P" + std::to_string(i + 1) + " -" + std::to_string(loss);
        firstLoss = false;
    }

    if (!anyStockLoss)
        resultText_ = "NO STOCK LOST";
    else
        resultText_ += " STOCK";

    if (winnerPlayer_ >= 0)
        resultText_ = "P" + std::to_string(winnerPlayer_ + 1) + " WINS / " + resultText_;
    else if (resolution.hasFalseStart)
        resultText_ = "NO VALID WINNER / " + resultText_;

    if (anyStockLoss)
    {
        Audio::Play(gunshotSeHandle_);
        Audio::Play(fallSeHandle_);
    }

    const int aliveCount = GetAliveCount();
    if (aliveCount == 1)
    {
        for (int i = 0; i < PLAYER_COUNT; ++i)
        {
            if (players_[i].stock > 0)
            {
                winnerPlayer_ = i;
                break;
            }
        }
        gameOver_ = true;
        resultText_ = "P" + std::to_string(winnerPlayer_ + 1) + " WINS THE GAME";
    }
    else if (aliveCount == 0)
    {
        gameOver_ = true;
        winnerPlayer_ = -1;
        resultText_ = "DRAW - ALL PLAYERS OUT";
    }

    for (auto& button : stopButtons_)
    {
        if (button)
            button->SetActive(false);
    }

    if (startButton_)
    {
        startButton_->SetText(gameOver_ ? "RESTART" : "NEXT");
        startButton_->SetActive(true);
    }
}

//毎フレームの更新処理
void PlaySceneButton::Update()
{
    if (!timer_)
        return;

    UpdateTimer();
    UpdateVibration();

    if (startButton_)
        startButton_->Update();
    for (auto& button : stopButtons_)
    {
        if (button)
            button->Update();
    }

    if (roundFinishedThisFrame_)
        roundFinishedThisFrame_ = false;
    else
    {
        UpdateInput();
        roundFinishedThisFrame_ = false;
    }

}

//入力時の短い振動を終了する
void PlaySceneButton::UpdateVibration()
{
    for (int i = 0; i < PLAYER_COUNT; ++i)
    {
        if (vibrationPending_[i] &&
            std::chrono::steady_clock::now() >= vibrationEndTime_[i])
        {
            Input::SetPadVibration(0, 0, i);
            vibrationPending_[i] = false;
        }
    }
}

//タイマーとハートビートを更新する
void PlaySceneButton::UpdateTimer()
{
    const bool wasWaiting = timer_->IsWaiting();
    timer_->Update();

    if (wasWaiting && timer_->IsRunning())
        Audio::Play(countdownSeHandle_);

    const float deltaTime = ImGui::GetCurrentContext()
        ? ImGui::GetIO().DeltaTime
        : 0.0f;

    if (timer_->IsRunning())
    {
        if (!heartBeat_.IsActive())
            heartBeat_.Start();
        heartBeat_.Update(deltaTime);
    }
    else if (heartBeat_.IsActive())
    {
        heartBeat_.Stop();
    }
}

//キーボードとコントローラーの入力を処理する
void PlaySceneButton::UpdateInput()
{
    const bool keyboardStart =
        Input::IsKeyDown(DIK_SPACE) || Input::IsKeyDown(DIK_RETURN);

    if (gameOver_)
    {
        if (keyboardStart)
            OnStartButtonClicked();
        return;
    }

    if (gameFinished_)
    {
        for (int i = 0; i < PLAYER_COUNT; ++i)
        {
            if (players_[i].stock > 0 &&
                Input::IsPadButtonDown(XINPUT_GAMEPAD_A, i))
            {
                players_[i].ready = true;
            }
        }

        if (keyboardStart)
        {
            for (auto& player : players_)
            {
                if (player.stock > 0)
                    player.ready = true;
            }
        }

        if (AreAlivePlayersReady())
            OnStartClicked();
        return;
    }

    if (!timer_->IsWaiting() && !timer_->IsRunning() && !hasResult_)
    {
        if (keyboardStart)
        {
            OnStartClicked();
            return;
        }

        for (int i = 0; i < PLAYER_COUNT; ++i)
        {
            if (players_[i].stock > 0 &&
                Input::IsPadButtonDown(XINPUT_GAMEPAD_A, i))
            {
                OnStartClicked();
                return;
            }
        }
        return;
    }

    if (!timer_->IsRunning())
        return;

    constexpr int STOP_KEYS[PLAYER_COUNT] = {
        DIK_1, DIK_2, DIK_3, DIK_4
    };
    for (int i = 0; i < PLAYER_COUNT; ++i)
    {
        if (players_[i].stock > 0 &&
            (Input::IsPadButtonDown(XINPUT_GAMEPAD_A, i) ||
             Input::IsKeyDown(STOP_KEYS[i])))
        {
            OnStopClicked(i);
        }
    }
}

void PlaySceneButton::Draw()
{
    controllerTest_.Draw();

    if (!font_ || !timer_ || !ImGui::GetCurrentContext())
        return;

    if (startButton_)
        startButton_->Draw();
    for (auto& button : stopButtons_)
    {
        if (button)
            button->Draw();
    }

    DrawInterface();
}

//プレイヤー情報やラウンド結果を画面に描画する
void PlaySceneButton::DrawInterface()
{
    char buffer[96]{};
    const float resultY = screenHeight_ * 0.5f - 40.0f;

    if (timer_->GetTargetSeconds() > 0)
    {
        std::snprintf(buffer, sizeof(buffer), "TARGET: %d", timer_->GetTargetSeconds());
        font_->Draw(screenWidth_ * 0.5f - 100.0f, 20.0f, buffer, 0xFFFFFFFF);
    }

    if (timer_->IsWaiting())
    {
        const double waitElapsed = std::chrono::duration<double>(
            std::chrono::steady_clock::now() - countdownStartTime_).count();
        constexpr double FADE_START = 3.0;
        constexpr double FADE_END = 5.0;
        const double opacity = waitElapsed <= FADE_START
            ? 1.0
            : (std::max)(0.0, 1.0 - (waitElapsed - FADE_START) / (FADE_END - FADE_START));
        const unsigned int alpha = static_cast<unsigned int>(opacity * 255.0);
        const unsigned int messageColor = (alpha << 24) | 0x00FFFFFF;

        std::snprintf(buffer, sizeof(buffer), "Target: %d seconds", timer_->GetTargetSeconds());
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
    if (timer_->GetTargetSeconds() > 0 &&
        (timer_->IsRunning() || (gameFinished_ && timer_->IsStopped())))
    {
        const double elapsed = timer_->GetElapsedSeconds();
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

    for (int i = 0; i < PLAYER_COUNT; ++i)
    {
        const bool rightSide = i == 1 || i == 3;
        const bool upperSide = i == 0 || i == 1;
        const float x = rightSide ? screenWidth_ - 230.0f : 24.0f;
        const float y = upperSide ? 88.0f : screenHeight_ - 118.0f;

        std::snprintf(buffer, sizeof(buffer), "P%0d  STOCK: %d", i + 1, players_[i].stock);
        font_->Draw(x, y, buffer, players_[i].stock > 0 ? 0xFFFFFFFF : 0xFF777777);


        //プレイヤーの入力状態とラウンド結果に応じて表示を変更
        //"LOCK"は入力済みだが、全員の結果がまだ確定していない状態
        if (players_[i].pressed)
        {
            if (!gameFinished_)
            {
                font_->Draw(x, y + 30.0f, "LOCK", 0xFFFF5555);
            }
            else
            {

                //結果確定後は押した時間を表示
                //フライングしたプレイヤーの時間だけ赤色にする
                std::snprintf(
                    buffer,
                    sizeof(buffer),
                    "%.2f",
                    players_[i].pressTime
                );

                font_->Draw(
                    x,
                    y + 30.0f,
                    buffer,
                    players_[i].falseStart ? 0xFFFF5555 : 0xFFFFFFFF
                );
            }

            //結果確定後に残機が0の場合は"OUT"を表示
            if (gameFinished_ && players_[i].stock <= 0)
                font_->Draw(x, y + 58.0f, "OUT", 0xFFFF5555);
        }
        else if (gameFinished_ && players_[i].stock <= 0)
        {
            font_->Draw(x, y + 30.0f, "OUT", 0xFFFF5555);
        }

        else if (players_[i].stock <= 0)
            font_->Draw(x, y + 30.0f, "OUT", 0xFFFF5555);
        else if (gameFinished_ && !gameOver_)
        {
            font_->Draw(
                x, y + 30.0f,
                players_[i].ready ? "READY" : "PRESS A",
                players_[i].ready ? 0xFF55FF55 : 0xFFFFFFFF);
        }
    }

    if (hasResult_)
    {
        font_->Draw(
            screenWidth_ * 0.5f - 250.0f,
            resultY,
            resultText_.c_str(),
            0xFFFFFFFF);

        if (!gameOver_)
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
