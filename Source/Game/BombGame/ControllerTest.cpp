#include "ControllerTest.hpp"
#include "Input.hpp"
#include <imgui.h>

//振動の強さ
namespace
{
    constexpr int VIBRATION_POWER = 40000;

    //振動時間
    constexpr float VIBRATION_TIME = 0.35f;

    //振動と振動の間隔
    constexpr float VIBRATION_INTERVAL = 0.25f;
}


//振動を停止
void ControllerTest::StopAll()
{
    for (int padID = 0; padID < 4; ++padID)
        Input::SetPadVibration(0, 0, padID);

    targetPad_ = -1;
}


//LまたはRを1回振動
void ControllerTest::StartSingle(int padID)
{
    StopAll();

    mode_ = VibrationMode::Single;

    targetPad_ = padID;
    timer_ = VIBRATION_TIME;

    Input::SetPadVibration(
        VIBRATION_POWER,
        VIBRATION_POWER,
        padID
    );
}


//W-Check開始
void ControllerTest::StartIdentify()
{
    StopAll();

    mode_ = VibrationMode::Identify;
    step_ = 0;

    StartIdentifyStep();
}


//W-Checkの各段階
void ControllerTest::StartIdentifyStep()
{
    //まず両方の振動を停止
    StopAll();

    //8段階終了したら完了
    if (step_ >= 7)
    {
        mode_ = VibrationMode::None;
        timer_ = 0.0f;
        return;
    }

    //0,2,4,6:各パッドを振動
    //1,3,5:間隔
    if (step_ % 2 == 0)
    {
        targetPad_ = step_ / 2;

        Input::SetPadVibration(
            VIBRATION_POWER,
            VIBRATION_POWER,
            targetPad_
        );

        timer_ = VIBRATION_TIME;
    }
    else
        timer_ = VIBRATION_INTERVAL;
}


//振動状態を更新
void ControllerTest::UpdateVibration(float deltaTime)
{
    if (mode_ == VibrationMode::None)
    {
        return;
    }

    timer_ -= deltaTime;

    if (timer_ > 0.0f)
    {
        return;
    }

    //単体振動の場合は終了
    if (mode_ == VibrationMode::Single)
    {
        StopAll();
        mode_ = VibrationMode::None;
        return;
    }

    //W-Checkの場合は次の段階へ
    if (mode_ == VibrationMode::Identify)
    {
        step_++;
        StartIdentifyStep();
    }
}


//ImGui描画
void ControllerTest::Draw()
{
    if (!ImGui::GetCurrentContext())
    {
        return;
    }

    //振動処理
    UpdateVibration(ImGui::GetIO().DeltaTime);

    if (ImGui::Begin("ControllerTest"))
    {
        ImGui::Text("Controller Assignment");
        ImGui::Separator();

        ImGui::Text("P1 : XInput Pad 0");
        ImGui::Text("P2 : XInput Pad 1");
        ImGui::Text("P3 : XInput Pad 2");
        ImGui::Text("P4 : XInput Pad 3");

        ImGui::Spacing();

        if (ImGui::Button("P1-Check"))
        {
            StartSingle(0);
        }

        ImGui::SameLine();

        if (ImGui::Button("P2-Check"))
        {
            StartSingle(1);
        }

        ImGui::SameLine();

        if (ImGui::Button("P3-Check"))
            StartSingle(2);

        ImGui::SameLine();

        if (ImGui::Button("P4-Check"))
            StartSingle(3);

        ImGui::Spacing();

        if (ImGui::Button("All-Check"))
        {
            StartIdentify();
        }

        ImGui::Separator();

        if (mode_ == VibrationMode::None)
        {
            ImGui::Text("Status : Ready");
        }
        else if (mode_ == VibrationMode::Single)
        {
            ImGui::Text("Status : Pad %d vibrating", targetPad_);
        }
        else if (mode_ == VibrationMode::Identify)
        {
            ImGui::Text("Status : Identifying...");
        }
    }

    ImGui::End();
}
