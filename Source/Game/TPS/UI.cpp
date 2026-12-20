#include "UI.hpp"

UI::UI(GameObject* parent, const char* name)
    :GameObject(parent, name)
{
}

UI::~UI()
{
}

void UI::Initialize()
{
}

void UI::Update()
{
}

void UI::Draw()
{
    Image::SetTransform(hPict_, transform_);
    Image::Draw(hPict_);
}

void UI::Release()
{
}
