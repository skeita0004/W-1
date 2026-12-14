#pragma once
#include "GameObject.hpp"

class Bullet : public GameObject
{
public:
	Bullet(GameObject* parent);
	~Bullet();
	void Initialize() override;
	void Update() override;
	void Draw() override;
	void Release() override;

	void SetPlayerPos(const Transform& playerTransform);
private:
	int hModel_;

	XMFLOAT3 dir_;
	float speed_;
};