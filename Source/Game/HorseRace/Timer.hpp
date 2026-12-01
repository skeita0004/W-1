#pragma once
#include "GameObject.hpp"
#include "Text.hpp"
#include "Horse.hpp"

class Timer : public GameObject
{
public:
    Timer(GameObject* parent);
    void Initialize() override;
    void Update() override;
    void Draw() override;
    void Release() override;

    void SetHorse(Horse* horse)
    {
        horse_ = horse;
    }

    static float GetTime()
    {
        return timer_;
    }
private:
    Text* pText_;

    Horse* horse_;

    inline static float timer_;
};