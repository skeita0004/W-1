#pragma once
#include "GameObject.hpp"
#include "Image.hpp"
#include "Text.hpp"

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
    Text* text_;
};