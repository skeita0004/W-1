// Engine
#include "Input.hpp"
#include "Image.hpp"
#include "Audio.hpp"
#include "SceneManager.hpp"
#include "CameraSet.hpp"

// Game
#include "UI.hpp"
#include "Bomb.hpp"

// その他
#include <DirectXMath.h>
#include "imgui.h"
#include <cmath>
#include <random>
#include <cfloat>

using namespace DirectX;
using namespace Config;
using namespace std;

// staticメンバの実体 ※これ書かないとスコア加算されない
float UI::Reference_Timer_ = {};

namespace
{
    const int str_num = 64;

    // UIの初期値(一応あると楽だからここに)
    const XMFLOAT3 Init_Pos[UI::Image_Max] = { // 位置
        {0.0f,-0.6f,0.0f},
        {-0.45f,-0.6f,0.0f},
        {  0.0f,-0.6f,0.0f},
        { 0.45f,-0.6f,0.0f},
        {-0.45f,-0.35f,0.0f},
        {  0.0f,-0.35f,0.0f},
        { 0.45f,-0.35f,0.0f},
        { 0.45f,-0.35f,0.0f},
        {  0.0f,  0.0f,0.0f},
        {-0.25f,-0.25f,0.0f}, // 1P
        { 0.25f,-0.25f,0.0f}, // 2P
        {-0.75f,-0.25f,0.0f}, // 3P
        { 0.75f,-0.25f,0.0f}  // 4P
    };
    const XMFLOAT3 Init_Rot[UI::Image_Max] = { // 回転
        {0.0f,0.0f,0.0f},
        {0.0f,0.0f,0.0f},
        {0.0f,0.0f,0.0f},
        {0.0f,0.0f,0.0f},
        {0.0f,0.0f,0.0f},
        {0.0f,0.0f,0.0f},
        {0.0f,0.0f,0.0f},
        {0.0f,0.0f,0.0f},
        {0.0f,0.0f,0.0f},
        {0.0f,0.0f,0.0f},
        {0.0f,0.0f,0.0f},
        {0.0f,0.0f,0.0f},
        {0.0f,0.0f,0.0f}
    };
    const XMFLOAT3 Init_Sca[UI::Image_Max] = { // 拡大率
        {1.6f,1.0f,0.0f},
        {0.285f,0.225f,0.0f},
        {0.285f,0.225f,0.0f},
        {0.285f,0.225f,0.0f},
        {0.5f,0.5f,0.0f},
        {0.5f,0.5f,0.0f},
        {0.5f,0.5f,0.0f},
        {0.5f,0.5f,0.0f},
        {2.5f,2.0f,0.0f},
        {0.5f,0.5f,0.0f},
        {0.5f,0.5f,0.0f},
        {0.5f,0.5f,0.0f},
        {0.5f,0.5f,0.0f}
    };
}

// コンストラクタ
UI::UI(GameObject* parent)
    : GameObject(parent, "UI"),
    position_   {{ 0.0f,0.0f,0.0f }}, // 位置
    rotate_     {{ 0.0f,0.0f,0.0f }}, // 回転
    scale_      {{ 0.0f,0.0f,0.0f }}, // 拡大率
    hImage_     {(-1)},   // 画像読み込み
    hSound_     {(-1)},   // サウンド読み込み
    alive_      {true,true,true,true},       // プレイヤーの生存状況
    Game_Timer_ ((float)20 - (rand() % 10)), // 試合時間(10～20)
    RoundInterval_(true), // ラウンドのインターバルに入っているかどうか？ ※ false インターバル無し / true インターバル中
    GamePreparation_{true,true,true,true}, // 各プレイヤーの準備OKか？ ※ false 準備OK / true 準備中
    // 新しく追加↓
    choicePlayer_{-1,-1,-1},
    choiceButton_{},
    choiceCount_(0),
    timerPaused_(false)
{
}

// デストラクタ
UI::~UI()
{
}

// 初期化
void UI::Initialize()
{
    // UIの画像のロード
    {
        hImage_[Back_Board]
            = Image::Load("Image/BombGame/UI_1.png");    // 木材
        hImage_[Selection_Board_A]
            = Image::Load("Image/BombGame/Paper.png");   // 羊皮紙
        hImage_[Selection_Board_B]
            = Image::Load("Image/BombGame/Paper.png");   // 羊皮紙
        hImage_[Selection_Board_C]
            = Image::Load("Image/BombGame/Paper.png");   // 羊皮紙
        hImage_[Button_A]
            = Image::Load("Image/BombGame/Button_A.png");   // X-box ボタン(A)
        hImage_[Button_B]
            = Image::Load("Image/BombGame/Button_B.png");   // X-box ボタン(B)
        hImage_[Button_Y]
            = Image::Load("Image/BombGame/Button_Y.png");   // X-box ボタン(Y)
        hImage_[Button_X]
            = Image::Load("Image/BombGame/Button_X.png");   // X-box ボタン(X)

        assert(hImage_[Back_Board] >= 0);
        assert(hImage_[Selection_Board_A] >= 0);
        assert(hImage_[Selection_Board_B] >= 0);
        assert(hImage_[Selection_Board_C] >= 0);
        assert(hImage_[Button_A] >= 0);
        assert(hImage_[Button_B] >= 0);
        assert(hImage_[Button_Y] >= 0);
        assert(hImage_[Button_X] >= 0);
    }

    // サウンドデータのロード
    {
        hSound_
            = Audio::Load("Audio/BombGame/Wind.wav"); // 風の音
        assert(hSound_ >= 0);
    }

    // 一応あると楽だからここに
    for (int i = 0; i < UI_Max; i++)
    {
        position_[i] = Init_Pos[i];
        rotate_[i]   = Init_Rot[i];
        scale_[i]    = Init_Sca[i];
    }

    //sc = FindObject<Clay>("Clay");
    bomb = FindObject<Bomb>("Bomb");

    textSelection_.Initialize("Fonts/Rye-Regular.ttf", 52.0f);
    textTimer_.Initialize("Fonts/Rye-Regular.ttf", 86.0f);
    textPreparation_.Initialize("Fonts/Rye-Regular.ttf", 72.0f);
    textOK_.Initialize("Fonts/Rye-Regular.ttf", 110.0f);

    RandomizeChoices();
}

// 更新
void UI::Update()
{
    if (RoundInterval_)
    {
        for (int i = 0; i < PLAYER_NUM; i++)
        {
            if(Input::IsPadButtonDown(XINPUT_GAMEPAD_B, i) /*|| Input::IsKeyDown(DIK_W)*/)
            {
                GamePreparation_[i] = false;
            }
        }

        if (!GamePreparation_[PLAYER_1] && !GamePreparation_[PLAYER_2]
           && !GamePreparation_[PLAYER_3] && !GamePreparation_[PLAYER_4])
        {
            RoundInterval_ = false;
        }
    }
    if (!RoundInterval_)
    {
        if (bomb == nullptr) bomb = FindObject<Bomb>("Bomb");
        Reference_Timer_ = Game_Timer_;
        if (!timerPaused_ && Game_Timer_ > 0.0f)
        {
            Game_Timer_ -= 0.02f;
            if (Game_Timer_ < 0.0f) Game_Timer_ = 0.0f;
        }
    }

    //Reference_Timer_ = Game_Timer_;

    // 時間仮置き
    //if (Game_Timer_ >= 0.0f)
    //{
    //    Game_Timer_ -= 0.02f;
    //    if (Game_Timer_ <= 0.0f) {
    //        Game_Timer_ = 0.0f;
    //        /*
    //        // 敵がもういなかったらクリア画面へ
    //        SceneManager* pSceneManager = FindObject<SceneManager>("SceneManager");
    //        if (pSceneManager)
    //        {
    //            pSceneManager->ChangeScene(SceneManager::SceneID::RESULT);
    //        }
    //        */
    //    }
    //}

    // 発砲ごとに残弾数消費
    {
        /*
        bool triggerNow[PLAYER_NUM]
            = { Input::GetPadTrrigerR(PLAYER_1) > TRIGGER_THRESHOLD,
                Input::GetPadTrrigerR(PLAYER_2) > TRIGGER_THRESHOLD};

        // 発砲するごとに弾を消費
        {
            if ((Input::IsMouseButtonDown(PLAYER_1)
                 || Input::IsPadButtonDown(XINPUT_GAMEPAD_B, PLAYER_1)
                 || triggerNow[PLAYER_1] && !triggerOld_[PLAYER_1]))
            {
                Audio::Play(hSound_);
                Bullet_num[PLAYER_1]--;

                // 振動時間をリセット
                VibrationTimer_[PLAYER_1] = VIBRATION_TIME;
            }
            if ((Input::IsMouseButtonDown(PLAYER_2)
                 || Input::IsPadButtonDown(XINPUT_GAMEPAD_B, PLAYER_2)
                 || triggerNow[PLAYER_2] && !triggerOld_[PLAYER_2]))
            {
                Audio::Play(hSound_);
                Bullet_num[PLAYER_2]--;

                // 振動時間をリセット
                VibrationTimer_[PLAYER_2] = VIBRATION_TIME;
            }
        }

        // 仮追加
        // 振動時間の更新
        for (int i = 0; i < PLAYER_NUM; i++)
        {
            if (VibrationTimer_[i] > 0.0f)
            {
                VibrationTimer_[i] -= 0.02f;

                // 振動開始
                ZeroMemory(&vibration, sizeof(XINPUT_VIBRATION));
                vibration.wLeftMotorSpeed  = 65535 / 2;     // 左モーターの強さ
                vibration.wRightMotorSpeed = 65535; // 右モーターの強さ
                XInputSetState(i, &vibration);
            }
            else
            {
                // 振動停止
                VibrationTimer_[i] = 0.0f;
                ZeroMemory(&vibration, sizeof(XINPUT_VIBRATION));
                XInputSetState(i, &vibration);
            }
        }

        triggerOld_[PLAYER_1] = triggerNow[PLAYER_1];
        triggerOld_[PLAYER_2] = triggerNow[PLAYER_2];
        */
    }
}

// 描画
void UI::Draw()
{
    if (RoundInterval_)
    {
        // プレイヤーの爆弾を隠す為の木板の画像
        {
            transform_.position = Init_Pos[Preparation_Board];  // 位置
            transform_.scale = Init_Sca[Preparation_Board];  // 拡大率

            Image::SetTransform(hImage_[Back_Board], transform_);
            Image::Draw(hImage_[Back_Board]);
        }

        for (int i = Preparation_1P; i < Image_Max; i++)
        {
            transform_.position = Init_Pos[i];  // 位置
            transform_.scale = Init_Sca[i];  // 拡大率

            // 各プレイヤー分表示、Bボタンを押したら消える
            if (GamePreparation_[i - Preparation_1P])
            {
                Image::SetTransform(hImage_[Button_B], transform_);
                Image::Draw(hImage_[Button_B]);
            }
            else
            {
                //とりあえず仮にプレイヤーの選択肢を表示
                {
                    char str[str_num];
                    if (!GamePreparation_[PLAYER_1])
                    {
                        sprintf_s(str, "OK!");
                        textOK_.Draw(90 + (320 * 1), 400, str);
                    }
                    if (!GamePreparation_[PLAYER_2])
                    {
                        sprintf_s(str, "OK!");
                        textOK_.Draw(90 + (320 * 2), 400, str);
                    }
                    if (!GamePreparation_[PLAYER_3])
                    {
                        sprintf_s(str, "OK!");
                        textOK_.Draw(90 + (320 * 0), 400, str);
                    }
                    if (!GamePreparation_[PLAYER_4])
                    {
                        sprintf_s(str, "OK!");
                        textOK_.Draw(90 + (320 * 3), 400, str);
                    }
                }
            }
        }

        //とりあえず仮にプレイヤーの選択肢を表示
        {
            char str[str_num];
            sprintf_s(str, "Player3");
            textPreparation_.Draw(55, 300, str);

            sprintf_s(str, "Player1");
            textPreparation_.Draw(55 + 315, 300, str);

            sprintf_s(str, "Player2");
            textPreparation_.Draw(55 + 315*2, 300, str);

            sprintf_s(str, "Player4");
            textPreparation_.Draw(55 + 315*3, 300, str);

  /*          sprintf_s(str, "OK!");
            textOK_.Draw( 90, 400, str);
            textOK_.Draw(90 + 320, 400, str);
            textOK_.Draw(90 + 320*2, 400, str);
            textOK_.Draw(90 + 320*3, 400, str);*/
        }
    }
    if (!RoundInterval_)
    {
        // 選択肢の背景板の画像表示
        {
            transform_.position = Init_Pos[Back_Board];  // 位置
            transform_.scale    = Init_Sca[Back_Board];  // 拡大率

            Image::SetTransform(hImage_[Back_Board], transform_);
            Image::Draw(hImage_[Back_Board]);
        }

        // タイマー表示
       /* {
            char str[str_num];
            sprintf_s(str, "%.1f", Game_Timer_);
            if (Game_Timer_ > 10.0f) {
                textTimer_.Draw(540, 10, str);
            }
            else {
                textTimer_.Draw(570, 10, str);
            }
            sprintf_s(str, "s");
            textTimer_.Draw(720, 10, str);
        }*/

        // スコア表示
        {
            char str[str_num];
            //const int score1P = (sc != nullptr) ? sc->GetTotalScore_1P() : 0;
            //const int score2P = (sc != nullptr) ? sc->GetTotalScore_2P() : 0;

            //sprintf_s(str, "1P :%.5d", sc->GetTotalScore_1P());
            //textSelection_.Draw(120, 20, str);

            //sprintf_s(str, "2P :%.5d", sc->GetTotalScore_2P());
            //textSelection_.Draw(880, 20, str);

            // とりあえず仮にプレイヤーの選択肢を表示
            //{
            //    sprintf_s(str, "Player2");
            //    textSelection_.Draw(265, 550, str);

            //    sprintf_s(str, "Player3");
            //    textSelection_.Draw(555, 550, str);

            //    sprintf_s(str, "Player4");
            //    textSelection_.Draw(845, 550, str);
            //}

            // 選択肢は生存かつ爆弾所持者以外のみ表示する。
            const float xPositions[3] = {-0.45f, 0.0f, 0.45f};
            const int boardImages[3] = {Selection_Board_A, Selection_Board_B, Selection_Board_C};
            const int buttonY[3] = {Button_A, Button_B, Button_X};
            (void)buttonY;
            for (int i = 0; i < choiceCount_; ++i)
            {
                transform_.position = {xPositions[i], -0.6f, 0.0f};
                transform_.scale = scale_[boardImages[i]];
                Image::SetTransform(hImage_[boardImages[i]], transform_);
                Image::Draw(hImage_[boardImages[i]]);

                const int image = GetButtonImage(choiceButton_[i]);
                transform_.position = {xPositions[i], -0.35f, 0.0f};
                transform_.scale = scale_[image];
                Image::SetTransform(hImage_[image], transform_);
                Image::Draw(hImage_[image]);

                char name[str_num];
                sprintf_s(name, "Player%d", choicePlayer_[i] + 1);
                textSelection_.Draw(265 + i * 290, 550, name);
            }

        }

        // ImGui (デバック用)
        {
            /*
            // ======= UIの位置座標 =======
            ImGui::Begin("UI_position");
            ImGui::InputFloat("pos.X1", &position_[0].x);
            ImGui::InputFloat("pos.Y1", &position_[0].y);
            //ImGui::InputFloat("pos.Z1", &position_[0].z);
            ImGui::InputFloat("pos.X2", &position_[1].x);
            ImGui::InputFloat("pos.Y2", &position_[1].y);
            //ImGui::InputFloat("pos.Z2", &position_[1].z);
            ImGui::End();
            */
        }
    }
}

// 開放
void UI::Release()
{
}

void UI::SetAlivePlayers(const bool alive[PLAYER_NUM])
{
    for (int i = 0; i < PLAYER_NUM; ++i) alive_[i] = alive[i];
    RandomizeChoices();
}

void UI::RandomizeChoices()
{
    if (bomb == nullptr) bomb = FindObject<Bomb>("Bomb");

    std::vector<int> players;
    for (int i = 0; i < PLAYER_NUM; ++i)
    {
        const bool isAlive = (bomb != nullptr) ? bomb->IsPlayerAlive(i) : alive_[i];
        const bool isOwner = (bomb != nullptr) ? (bomb->GetPossessionPlayer() == i) : false;
        if (isAlive && !isOwner) players.push_back(i);
    }

    // 選択対象とボタンの両方をランダム化する。
    for (int i = static_cast<int>(players.size()) - 1; i > 0; --i)
        std::swap(players[i], players[rand() % (i + 1)]);

    const int allButtons[4] = {XINPUT_GAMEPAD_A, XINPUT_GAMEPAD_B,
                               XINPUT_GAMEPAD_X, XINPUT_GAMEPAD_Y};
    int buttons[4] = {0,1,2,3};
    for (int i = 3; i > 0; --i)
        std::swap(buttons[i], buttons[rand() % (i + 1)]);

    choiceCount_ = static_cast<int>(players.size());
    if (choiceCount_ > 3) choiceCount_ = 3;
    for (int i = 0; i < 3; ++i)
    {
        choicePlayer_[i] = (i < choiceCount_) ? players[i] : -1;
        choiceButton_[i] = allButtons[buttons[i]];
    }
}

int UI::GetTargetForButton(int buttonCode) const
{
    for (int i = 0; i < choiceCount_; ++i)
        if (choiceButton_[i] == buttonCode) return choicePlayer_[i];
    return -1;
}

int UI::GetButtonImage(int buttonCode) const
{
    switch (buttonCode)
    {
        case XINPUT_GAMEPAD_A: return Button_A;
        case XINPUT_GAMEPAD_B: return Button_B;
        case XINPUT_GAMEPAD_X: return Button_X;
        case XINPUT_GAMEPAD_Y: return Button_Y;
        default: return Button_A;
    }
}

const char* UI::GetButtonName(int buttonCode) const
{
    switch (buttonCode)
    {
        case XINPUT_GAMEPAD_A: return "A";
        case XINPUT_GAMEPAD_B: return "B";
        case XINPUT_GAMEPAD_X: return "X";
        case XINPUT_GAMEPAD_Y: return "Y";
        default: return "?";
    }
}

void UI::ResetTimer()
{
    Game_Timer_ = 20.0f - static_cast<float>(rand() % 10);
    Reference_Timer_ = Game_Timer_;
    timerPaused_ = false;
}