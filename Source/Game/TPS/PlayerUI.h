#pragma once
#include "UI.hpp"

class PlayerUI : public UI
{
public:
    PlayerUI(GameObject* parent);
    ~PlayerUI();
    void Initialize() override;
    void Update() override;
    void Draw() override;
    void Release() override;
};