#include "Player.hpp"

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
}

void Player::Draw()
{
    Model::SetTransform(hModel_, transform_);
    Renderer::Draw(hModel_);
}

void Player::Release()
{
}
