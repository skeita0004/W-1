#include "01GameTimer.hpp"

void GameTimer::Reset()
{
    targetSeconds_ = 0;
    waiting_ = false;
    startTime_ = Clock::time_point{};
    timer_.Reset();
}

void GameTimer::Start(int targetSeconds)
{
    Reset();
    targetSeconds_ = targetSeconds;
    startTime_ = Clock::now();
    waiting_ = true;
}

void GameTimer::Update()
{
    if (!waiting_)
        return;

    const auto now = Clock::now();
    const std::chrono::duration<double> elapsed = now - startTime_;

    if (elapsed.count() >= WAIT_SECONDS)
    {
        waiting_ = false;
        timer_.Start();
    }
}

double GameTimer::Stop()
{
    waiting_ = false;
    return timer_.Stop();
}

bool GameTimer::IsWaiting() const { return waiting_; }
bool GameTimer::IsRunning() const { return timer_.IsRunning(); }
bool GameTimer::IsStopped() const { return timer_.IsFinished(); }
int GameTimer::GetTargetSeconds() const { return targetSeconds_; }

double GameTimer::GetElapsedSeconds() const
{
    return timer_.GetElapsedSeconds();
}
