#include "Wall.hpp"

#include "Model.hpp"

Wall::Wall(GameObject* parent)
    :GameObject(parent, "Wall")
{
}

Wall::~Wall()
{
}

void Wall::Initialize()
{
    hModel_ = Model::Load("Model/TPS/Wall.fbx");
}

void Wall::Update()
{
}

void Wall::Draw()
{
    Model::SetTransform(hModel_, transform_);
    Renderer::Draw(hModel_);
}

void Wall::Release()
{
}
