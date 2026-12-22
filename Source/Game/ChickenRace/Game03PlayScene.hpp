#pragma once

#include "GameObject.hpp"

class SceneManager;
class Judge;

class Game03PlayScene : public GameObject
{
public:
	Game03PlayScene(GameObject *_pParent);

	void Initialize() override;
	void Update()     override;
	void Draw()       override;
	void Release()    override;

private:
	SceneManager *pSceneManager_;
	Judge        *pJudge_;
};