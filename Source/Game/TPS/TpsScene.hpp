#pragma once
#include "GameObject.hpp"

#include "CameraSet.hpp"

#include "Text.hpp"

class TpsScene : public GameObject
{
public:
	TpsScene(GameObject* parent);
	~TpsScene();
	void Initialize() override;
	void Update() override;
	void Draw() override;
	void Release() override;

    float GetGameTime() const
    {
        return gameTime_;
    }
private:
    float gameTime_;
    Text* text_;
};