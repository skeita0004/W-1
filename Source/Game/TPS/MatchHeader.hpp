#pragma once
#include "UI.hpp"

class MatchHeader : public UI
{
public:
    MatchHeader(GameObject* parent);
    ~MatchHeader();
    void Initialize() override;
    void Update() override;
    void Release() override;
};