#pragma once
#include "GameObject.hpp"

class Stage : public GameObject
{
public:
	Stage(GameObject* parent);
	~Stage();
	void Initialize() override;
	void Update() override;
	void Draw() override;
	void Release() override;
private:
	void SetStageCsv();
    void CreateStage();

    int hModel_;
};