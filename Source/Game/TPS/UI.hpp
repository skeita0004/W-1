#pragma once
#include "GameObject.hpp"

class UI : public GameObject
{
public:
    UI(GameObject* parent);
    ~UI();
    void Initialize() override;
    void Update() override;
    void Draw() override;
    void Release() override;
};