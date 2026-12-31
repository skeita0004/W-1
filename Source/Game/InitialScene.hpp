#pragma once

#include "GameObject.hpp"
#include "Text.hpp"

class SceneManager;

class InitialScene : public GameObject
{
public:
	InitialScene(GameObject* _pParent);

	void Initialize() override;
	void Update() override;
	void Draw() override;
	void Release() override;

private:
	int hModel_;
	
	Text* pText_;

	SceneManager* pSceneManager_;
};