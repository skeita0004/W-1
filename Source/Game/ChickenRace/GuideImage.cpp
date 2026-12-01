#include "GuideImage.hpp"

#include "Image.hpp"

GuideImage::GuideImage(GameObject* _pParent) :
	GameObject(_pParent, "GuideImage"),
	hImage_(-1)
{
}

void GuideImage::Initialize()
{
	hImage_ = Image::Load("Picture/ChickenRace/Guide.png");
	SetScale(0.25f, 0.25f, 1.0f);
}

void GuideImage::Update()
{
}

void GuideImage::Draw()
{
	Image::SetTransform(hImage_, transform_);
	Image::Draw(hImage_);
}

void GuideImage::Release()
{
}
