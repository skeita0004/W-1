#include "Timer.hpp"
#include <algorithm>

Engine::Timer::Timer(Engine::TimerMode mode, double durationSeconds)
    : mode_(mode),
    durationSeconds_(mode == TimerMode::CountDown
        ? (std::max)(0.0, durationSeconds)
        : 0.0)
{
}

void Engine::Timer::Start()
{
    //開始時は計測値をリセットする
    elapsedSeconds_ = 0.0;
    if (mode_ == TimerMode::CountDown && durationSeconds_ <= 0.0)
    {
        state_ = TimerState::Finished;
        return;
    }

    startTime_ = Clock::now();
    state_ = TimerState::Running;
}

double Engine::Timer::Stop()
{
    if (state_ == TimerState::Running)
    {
        //停止した時点の計測値を保存する
        elapsedSeconds_ = GetElapsedSeconds();
        state_ = TimerState::Finished;
    }

    return elapsedSeconds_;
}

void Engine::Timer::Reset()
{
    elapsedSeconds_ = 0.0;
    startTime_ = Clock::time_point{};
    state_ = TimerState::Ready;
}

void Engine::Timer::Update()
{
    if (state_ != TimerState::Running || mode_ != TimerMode::CountDown)
        return;

    //残り時間が0になったら終了状態にする
    if (GetElapsedSeconds() >= durationSeconds_)
    {
        elapsedSeconds_ = durationSeconds_;
        state_ = TimerState::Finished;
    }
}

double Engine::Timer::GetElapsedSeconds() const
{
    if (state_ != TimerState::Running)
        return elapsedSeconds_;

    //計測中は開始時刻から現在までの時間を返す
    const double elapsed = elapsedSeconds_ +
        std::chrono::duration<double>(Clock::now() - startTime_).count();
    if (mode_ == TimerMode::CountDown)
        return (std::min)(elapsed, durationSeconds_);

    return elapsed;
}

double Engine::Timer::GetRemainingSeconds() const
{
    if (mode_ != TimerMode::CountDown)
        return 0.0;

    return (std::max)(0.0, durationSeconds_ - GetElapsedSeconds());
}
