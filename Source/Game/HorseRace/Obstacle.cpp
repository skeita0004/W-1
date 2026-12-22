#include "Obstacle.hpp"
#include "Model.hpp"

Obstacle::Obstacle(GameObject* parent, const char* name)
	:GameObject(parent, name), hModel_(-1)
{  
}

void Obstacle::Initialize()
{
    GameObject* root = GetRootJob();

    GameObject* obj = root->FindChildObject("Horse");

    if (obj == nullptr)
    {
        obj = root->GetParent()->FindChildObject("Horse");
    }

    horse_ = dynamic_cast<Horse*>(obj);
}

void Obstacle::Update()
{    
}

void Obstacle::Draw()
{
    if (horse_ == nullptr)
        return;

    float horseZ = horse_->GetPosition().z;

    // 馬から前後5000以上離れていたら描画しない
    if (fabs(transform_.position.z - horseZ) > 5000.0f)
        return;

    Model::SetTransform(hModel_, transform_);
    Renderer::Draw(hModel_);

	//CollisionDraw();
}

void Obstacle::Release()
{
}

void Obstacle::SetPosition(XMFLOAT3 pos)
{
	transform_.position = pos;
}

void Obstacle::SetBoxCollider(XMFLOAT3 center, XMFLOAT3 size)
{
	AddCollider(new BoxCollider(center, size));
}
