#pragma once
#include "Item.hpp"

// 速度低下アイテム
class SpeedDown : public Item
{
public:
    SpeedDown(GameObject* parent);
    ~SpeedDown();
    void Initialize() override;
    void Update() override;
    void Draw() override;
    void Release() override;
    void OnCollision(GameObject* other) override;
};