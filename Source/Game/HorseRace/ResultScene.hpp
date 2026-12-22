#pragma once
#include "GameObject.hpp"
#include "Horse.hpp"
#include "Text.hpp"

class ResultScene : public GameObject
{
public:
	ResultScene(GameObject* parent);
	void Initialize() override;
	void Update() override;
	void Draw() override;
	void Release() override;
private:
	int hPict_;
	Horse* horse;

	Text* pText_;
};