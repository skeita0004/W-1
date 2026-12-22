#include "MatchHeader.hpp"
#include "FontText.hpp"

#include "Stage.hpp"

MatchHeader::MatchHeader(GameObject* parent)
    :UI(parent, "MatchHeader")
{
}

MatchHeader::~MatchHeader()
{
}

void MatchHeader::Initialize()
{
    OutputDebugStringA("PlayerUI Initialize\n");
    hPict_ = Image::Load("Picture/TPS/Score.png");
    transform_.position = {0.0f, 0.91f, 0.0f};
    SetDrawOrder(100);
}

void MatchHeader::Update()
{
    float scaleX = (float)Direct3D::screenWidth_ / 1920.0f;
    float scaleY = (float)Direct3D::screenHeight_ / 1080.0f;

    transform_.scale = XMFLOAT3(scaleX, scaleY, 1.0f);
}

void MatchHeader::Release()
{
}
