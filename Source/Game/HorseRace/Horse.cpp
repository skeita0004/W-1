#include "Horse.hpp"
#include "Model.hpp"
#include "Audio.hpp"
#include "CameraSet.hpp"
#include "Input.hpp"
#include "DeltaTime.hpp"

#include <imgui.h>

Horse::Horse(GameObject* parent)
	:GameObject(parent, "Horse"), hModel_(-1), sModel_(-1), speed_(0.0f), jumpPower_(600.0f),
	velocity_(-9.8f), gravity_(-980.0f), isGround_(true), isHit_(false), isStart_(false)
{
}

void Horse::Initialize()
{
	hModel_ = Model::Load("Model/HorseRace/HorsePlush.fbx");
	assert(hModel_ >= 0);
	sModel_ = Model::Load("Model/HorseRace/Shadow.fbx");
	
	transform_.position = XMFLOAT3(0, 0, 0);
    transform_.scale = XMFLOAT3(5, 5, 5);

	speed_ = 0.5f;

	knockbackVelocity_ = XMFLOAT3(0.0f, 0.0f, 0.0f);
	knockbackTime_ = 0.0f;

	XMFLOAT3 centerPos = { 0, 75, 0 };
	colPos_ = centerPos;
	AddCollider(new BoxCollider(colPos_, { 100, 100, 150 }));

	pText_ = new Text();
	pText_->Initialize();
}

void Horse::Update()
{
    if (isStart_ == false)
    {
        if (Input::IsPadButtonDown(XINPUT_GAMEPAD_A) || Input::IsKeyDown(DIK_SPACE))
        {
            isStart_ = true;
        }
    }
	else
	{
		static float dt;
		dt += DeltaTime::DeltaTime();

		if (knockbackTime_ > 0.0f)
		{
			NockBack();
		}
		else
		{
			Run();

			Jump();

			// 左右移動
			if (transform_.position.x < -1000.0f)
			{
				transform_.position.x = -1000.0f;
			}
			else if (transform_.position.x > 1000.0f)
			{
				transform_.position.x = 1000.0f;
			}
			if (Input::IsPadButton(XINPUT_GAMEPAD_DPAD_LEFT) || Input::IsKey(DIK_LEFT))
			{
				transform_.position.x -= 8.0f;
				transform_.rotate.y = -15.0f;
			}
			else if (Input::IsPadButton(XINPUT_GAMEPAD_DPAD_RIGHT) || Input::IsKey(DIK_RIGHT))
			{
				transform_.position.x += 8.0f;
				transform_.rotate.y = 15.0f;
			}
			else
			{
				transform_.rotate.y = 0.0f;
			}
		}

		if (speed_ >= 1.0f)
		{
			Input::SetPadVibration(0, 0, 0);
		}
	}

		const auto& camera{CameraSet::GetVirtualCamera(CameraSet::hNormalCamera)};
		camera->GetFarClip() = 5000;
		camera->GetTransform().position = XMFLOAT3(0.0f, 800.0f, transform_.position.z - 100.0f);
		camera->GetTargetTransform().position = XMFLOAT3(0.0f, 0.0f, transform_.position.z + 500.0f);

#if _DEBUG
		ImGui::Begin("Horse Info");
		ImGui::InputFloat("Position X", &transform_.position.x);
		ImGui::InputFloat("Position Y", &transform_.position.y);
		ImGui::InputFloat("Position Z", &transform_.position.z);
		ImGui::InputFloat("Speed", &speed_);
		ImGui::Text("Is Hit: %s", isHit_ ? "true" : "false");
		ImGui::End();
#endif
}


void Horse::Draw()
{
	if(isStart_ == false)
	pText_->Draw(512, 300, "Push A Button");

	// 馬本体
	Model::SetTransform(hModel_, transform_);
	Renderer::Draw(hModel_);

	// 影専用Transform
	Transform shadowTransform;

	shadowTransform.position = XMFLOAT3(
		transform_.position.x,
		1.0f,
		transform_.position.z
	);

	shadowTransform.rotate = transform_.rotate;
	shadowTransform.scale = XMFLOAT3(5, 5, 5);

	Model::SetTransform(sModel_, shadowTransform);
	Renderer::Draw(sModel_);

	
	//CollisionDraw();
}

void Horse::Release()
{
}

void Horse::Run()
{
	transform_.position.z += speed_;

	if (speed_ < 10.0f)
	{
		speed_ += (10.0f - speed_) * DeltaTime::DeltaTime();
	}
}
 
void Horse::Jump()
{
	// ジャンプ
	if ((Input::IsPadButtonDown(XINPUT_GAMEPAD_A) || Input::IsKeyDown(DIK_SPACE)) && isGround_)
	{
		velocity_ = jumpPower_;
		isGround_ = false;
	}
	// 重力
	velocity_ += gravity_ * DeltaTime::DeltaTime();

	// 座標更新
	transform_.position.y += velocity_ * DeltaTime::DeltaTime();

	// 着地判定
	if (transform_.position.y <= 0.0f)
	{
		transform_.position.y = 0.0f;
		velocity_ = 0.0f;
		isGround_ = true;
	}
}

void Horse::NockBack()
{
	if (knockbackTime_ > 0.0f)
	{
		transform_.position.x += knockbackVelocity_.x * DeltaTime::DeltaTime();
		transform_.position.z += knockbackVelocity_.z * DeltaTime::DeltaTime();

		knockbackTime_ -= DeltaTime::DeltaTime();

		return; // 通常移動を行わない
	}
}

void Horse::OnCollision(GameObject* pTarget)
{
	OutputDebugStringA("Horse OnCollision!!\n");

	if (pTarget == nullptr) return;

	// ノックバック中なら再設定しない
	if (knockbackTime_ > 0.0f) return;

	XMFLOAT3 playerPos = GetWorldPosition();
	XMFLOAT3 targetPos = pTarget->GetWorldPosition();

	// 障害物から離れる方向
	XMFLOAT3 dir;
	dir.x = playerPos.x - targetPos.x;
	dir.y = 0.0f;
	dir.z = playerPos.z - targetPos.z;

	float length = sqrtf(dir.x * dir.x + dir.z * dir.z);

	if (length > 0.001f)
	{
		dir.x /= length;
		dir.z /= length;
	}
	else
	{
		// 中心が完全に重なった場合の仮方向
		dir.x = 0.0f;
		dir.z = -1.0f;
	}

    // ノックバックの強さ
	float power = 700.0f;

	knockbackVelocity_.x = dir.x * power;
	knockbackVelocity_.y = 0.0f;
	knockbackVelocity_.z = dir.z * power;

	knockbackTime_ = 0.5f;

	speed_ = 0.1f;

	// コントローラー振動
	Input::SetPadVibration(65000, 65000, 0);
}
