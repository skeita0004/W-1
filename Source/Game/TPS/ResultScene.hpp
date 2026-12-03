#pragma once
#include "GameObject.hpp"

class ResultScene : public GameObject
{
public:
	ResultScene(GameObject* parent);
	virtual ~ResultScene();
	void Initialize() override;
	void Update() override;
	void Draw() override;
	void Release() override;
private:
};