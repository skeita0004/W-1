#include "Player.hpp"

#include "Input.hpp"

Player::Player(GameObject* parent)
    :GameObject(parent, "Player"), hModel_(0)   
{
}

Player::~Player()
{
}

void Player::Initialize()
{
    hModel_ = Model::Load("Model/TPS/Player.fbx");
}

void Player::Update()
{
    if (Input::IsKey(DIK_W))
    {
        transform_.position.z += 1.0f;
    }
}

void Player::Draw()
{
    Model::SetTransform(hModel_, transform_);
    Renderer::Draw(hModel_);
}

void Player::Release()
{
}
