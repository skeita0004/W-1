#pragma once
#include "GameObject.hpp"

class UnbreakableBlock : public GameObject
{
public:
	UnbreakableBlock(GameObject* parent);
	~UnbreakableBlock();
	void Initialize() override;
	void Update() override;
	void Draw() override;
	void Release() override;
    void OnCollision(GameObject* pOther) override;

private:
    int hModel_;
};