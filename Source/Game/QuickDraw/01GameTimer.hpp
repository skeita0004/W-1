#pragma once

#include "Timer.hpp"
#include <chrono>

//n秒の待機後に経過時間を計測するタイマー
class GameTimer
{
public:
    void Reset();
    void Start(int targetSeconds);
    void Update();
    double Stop();

    bool IsWaiting() const;
    bool IsRunning() const;
    bool IsStopped() const;
    int GetTargetSeconds() const;
    double GetElapsedSeconds() const;

private:
    using Clock = std::chrono::steady_clock;
	static constexpr double WAIT_SECONDS = 5.0;//ここで待機時間を設定（秒）

    Timer timer_{ TimerMode::CountUp };
    Clock::time_point startTime_{};
    int targetSeconds_ = 0;

    bool waiting_ = false;
};
