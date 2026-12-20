//
#pragma once

#include <chrono>

enum class TimerMode
{
    CountUp,
    CountDown
};

enum class TimerState
{
    Ready,
    Running,
    Finished
};

class Timer
{
public:
    explicit Timer(TimerMode mode, double durationSeconds = 0.0);

    void Start();
    double Stop();
    void Reset();
    void Update();

    TimerMode GetMode() const { return mode_; }
    TimerState GetState() const { return state_; }
    bool IsRunning() const { return state_ == TimerState::Running; }
    bool IsFinished() const { return state_ == TimerState::Finished; }
    double GetElapsedSeconds() const;
    double GetRemainingSeconds() const;

private:
    using Clock = std::chrono::steady_clock;

    TimerMode mode_;
    TimerState state_ = TimerState::Ready;
    double durationSeconds_ = 0.0;
    double elapsedSeconds_ = 0.0;
    Clock::time_point startTime_{};
};
