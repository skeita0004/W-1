#pragma once
#include "UI.hpp"

class MatchHeader : public UI
{
public:
    MatchHeader(GameObject* parent);
    ~MatchHeader();
    void Initialize() override;
    void Update() override;
    void Draw() override;
    void Release() override;
};