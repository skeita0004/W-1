//サンプルこーどは最後にある

#pragma once

#include <chrono>

namespace Engine
{
//タイマーの計測方法
enum class TimerMode
{
    //開始からの経過時間を計測
    CountUp,
    //指定時間からの残り時間を計測
    CountDown
};

//タイマーの現在の状態
enum class TimerState
{
    //開始前、またはリセット後
    Ready,
    //計測中
    Running,
    //停止操作、またはカウントダウン終了
    Finished
};

class Timer
{
public:
    //modeはカウント方式、durationSecondsはカウントダウン時間
    explicit Timer(TimerMode mode, double durationSeconds = 0.0);

    //計測を開始。開始するたびに計測値を0に戻す
    void Start();

    //計測を終了して経過秒数を返す
    double Stop();

    //計測値を0に戻してReady状態にする
    void Reset();

    //カウントダウンの終了状態を更新するため毎フレーム呼び出す
    void Update();

    //計測方法を取得
    TimerMode GetMode() const { return mode_; }

    //現在の状態を取得
    TimerState GetState() const { return state_; }

    //計測中かどうか
    bool IsRunning() const { return state_ == TimerState::Running; }

    //計測終了かどうか
    bool IsFinished() const { return state_ == TimerState::Finished; }

    //開始からの経過秒数を取得
    double GetElapsedSeconds() const;

    //カウントダウンの残り秒数を取得、カウントアップでは0を返す
    double GetRemainingSeconds() const;

private:
    using Clock = std::chrono::steady_clock;

    TimerMode mode_;
    TimerState state_ = TimerState::Ready;
    double durationSeconds_ = 0.0;
    double elapsedSeconds_ = 0.0;
    Clock::time_point startTime_{};
};
}

//サンプルコードbyじぇみに
/// <example>
/// <code>
/// Engine::Timer countUp(Engine::TimerMode::CountUp); //(Con)
/// countUp.Start();
/// countUp.Update();
/// double elapsed = countUp.GetElapsedSeconds();
/// countUp.Stop();
///
/// Engine::Timer countDown(Engine::TimerMode::CountDown, 10.0); //(Con)
/// countDown.Start();
/// countDown.Update(); // 毎フレーム呼び、終了状態を更新する。
/// double remaining = countDown.GetRemainingSeconds();
/// </code>
/// </example>
