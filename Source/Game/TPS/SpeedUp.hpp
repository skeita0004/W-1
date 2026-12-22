#pragma once
#include "Item.hpp"

class SpeedUp : public Item
{
public:
    SpeedUp(GameObject* parent, const std::string& name);
    ~SpeedUp();
    void Initialize() override;
    void Update() override;
    void Draw() override;
    void Release() override;
};