#include "MatchHeader.hpp"

#include "Stage.hpp"
#include "TpsScene.hpp"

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

    text_ = new Text();
    text_->Initialize();
}

void MatchHeader::Update()
{
    float scaleX = (float)Direct3D::screenWidth_ / 1920.0f;
    float scaleY = (float)Direct3D::screenHeight_ / 1080.0f;

    transform_.scale = XMFLOAT3(scaleX, scaleY, 1.0f);
}

void MatchHeader::Draw()
{
    // 背景画像
    Image::SetTransform(hPict_, transform_);
    Image::Draw(hPict_);

    GameObject* root = GetRootJob();

    // Stage取得
    Stage* stage = dynamic_cast<Stage*>(
        root->FindChildObject("Stage")
    );

    // TpsScene取得
    TpsScene* scene = dynamic_cast<TpsScene*>(
        root->FindChildObject("TpsScene")
    );

    if (!stage || !scene || !text_)
        return;

    // チームキル数
    text_->Draw(500, 40, "Team1");
    text_->Draw(600, 40, stage->GetKillCount(0));

    text_->Draw(950, 40, "Team2");
    text_->Draw(1050, 40, stage->GetKillCount(1));

    // 残り時間
    int time = (int)scene->GetGameTime();

    char timeText[32];
    sprintf_s(timeText, "%03d", time);

    text_->Draw(750, 40, timeText);
}

void MatchHeader::Release()
{
}
