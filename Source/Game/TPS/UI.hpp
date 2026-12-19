#pragma once
#include "GameObject.hpp"
#include "Image.hpp"

class UI : public GameObject
{
public:
    UI(GameObject* parent, const char* name);
    ~UI();
    void Initialize() override;
    void Update() override;
    void Draw() override;
    void Release() override;
protected:
    int hPict_;
};