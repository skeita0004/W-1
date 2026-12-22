#pragma once
#include "Item.hpp"

class Rapid : public Item
{
public:
    Rapid(GameObject* parent, const std::string& name);
    ~Rapid();
    void Initialize() override;
    void Update() override;
    void Draw() override;
    void Release() override;
};