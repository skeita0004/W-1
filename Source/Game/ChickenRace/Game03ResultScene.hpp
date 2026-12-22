#pragma once

#include "GameObject.hpp"

class SceneManager;
class Text;

class Game03ResultScene : public GameObject
{
public:
	Game03ResultScene(GameObject *_pParent);

	void Initialize() override;
	void Update()     override;
	void Draw()       override;
	void Release()    override;

private:
	SceneManager *pSceneManager_;
	Text *pText_;
};