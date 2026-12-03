#pragma once
#include "GameObject.hpp"

class BreakableBlock : public GameObject
{
public:
	BreakableBlock(GameObject* parent);
	~BreakableBlock();
	void Initialize() override;
	void Update() override;
	void Draw() override;
	void Release() override;

	void SetPosition(float x, float y, float z)
	{
		transform_.position = { x, y, z };
    }
private:
    int hModel_;
};