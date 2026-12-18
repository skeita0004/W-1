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
	void OnCollision(GameObject* pOther) override;

private:
    int hModel_;

    int durability_;
};