#pragma once
#include "Item.hpp"

// 射撃速度上昇アイテム
class Rapid : public Item
{
public:
    Rapid(GameObject* parent);
    ~Rapid();
    void Initialize() override;
    void Update() override;
    void Draw() override;
    void Release() override;
    void OnCollision(GameObject* other) override;
};