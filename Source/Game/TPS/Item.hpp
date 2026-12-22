#pragma once
#include "GameObject.hpp"

class Item : public GameObject
{
public:
    Item(GameObject* parent, const std::string& name);
    ~Item();
    void Initialize() override;
    void Update() override;
    void Draw() override;
    void Release() override;
private:
    int hModel_;
};