#pragma once
#include "Item.hpp"

// 速度上昇アイテム
class SpeedUp : public Item
{
public:
    SpeedUp(GameObject* parent);
    ~SpeedUp();
    void Initialize() override;
    void Update() override;
    void Draw() override;
    void Release() override;
    void OnCollision(GameObject* other) override;
};