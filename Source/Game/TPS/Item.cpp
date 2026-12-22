#include "Item.hpp"

Item::Item(GameObject* parent, const std::string& name)
    :GameObject(parent, name)
{
}

Item::~Item()
{
}

void Item::Initialize()
{
}

void Item::Update()
{
}

void Item::Draw()
{
    Model::SetTransform(hModel_, transform_);
    Renderer::Draw(hModel_);
}

void Item::Release()
{
}

void Item::OnCollision(GameObject* other)
{
}
