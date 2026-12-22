#pragma once
#include "Item.hpp"

class SpeedDown : public Item
{
public:
    SpeedDown(GameObject* parent, const std::string& name);
    ~SpeedDown();
    void Initialize() override;
    void Update() override;
    void Draw() override;
    void Release() override;
};