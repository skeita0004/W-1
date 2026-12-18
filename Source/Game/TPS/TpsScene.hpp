#pragma once
#include "GameObject.hpp"

#include "CameraSet.hpp"

class TpsScene : public GameObject
{
public:
	TpsScene(GameObject* parent);
	~TpsScene();
	void Initialize() override;
	void Update() override;
	void Draw() override;
	void Release() override;
private:
    float gameTime_;
};