#pragma once

#include "GameObject.hpp"

class SceneManager;
class TitleMessage;

class Game03TitleScene : public GameObject
{
public:
	Game03TitleScene(GameObject* _pParent);

	void Initialize() override;
	void Update()     override;
	void Draw()       override;
	void Release()    override;

private:
	SceneManager* pSceneManager_;

	TitleMessage* pTitleMessage_;

	bool isEnterSceneChange_;
};