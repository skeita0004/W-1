#include "Timer.hpp"
#include "DeltaTime.hpp"

Timer::Timer(GameObject* parent)
    :GameObject(parent, "Timer")
{
    timer_ = 0.0f;
}

void Timer::Initialize()
{
    pText_ = new Text();
    pText_->Initialize();
    SetDrawOrder(10000); // 描画順序を設定（大きいほど後に描画される）

    GameObject* root = GetRootJob();
    GameObject* obj = root->FindChildObject("Horse");
    horse_ = dynamic_cast<Horse*>(obj);
}

void Timer::Update()
{

    if (horse_ == nullptr)
        return;

    if (horse_->IsStart() == true)
    {
        timer_ += DeltaTime::DeltaTime();
    }
}

void Timer::Draw()
{
    pText_->Draw(512, 16, std::to_string(timer_).c_str());
}

void Timer::Release()
{
}
