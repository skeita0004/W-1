#pragma once
#include "Item.hpp"

// 罠アイテム
class Trap : public Item
{
public:
    Trap(GameObject* parent);
    ~Trap();
    void Initialize() override;
    void Update() override;
    void Draw() override;
    void Release() override;
    void OnCollision(GameObject* other) override;
};