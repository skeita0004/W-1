#include "MatchHeader.hpp"

MatchHeader::MatchHeader(GameObject* parent)
    :UI(parent, "MatchHeader")
{
}

MatchHeader::~MatchHeader()
{
}

void MatchHeader::Initialize()
{
    hPict_ = Image::Load("Picture/TPS/Score.png");
    transform_.position = {100.0f, 100.0f, 0.0f};
}

void MatchHeader::Update()
{
}

void MatchHeader::Draw()
{
    Image::SetTransform(hPict_, transform_);
    Image::Draw(hPict_);
}

void MatchHeader::Release()
{
}
