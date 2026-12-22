#pragma once

#include "GameObject.hpp"

class GuideImage : public GameObject
{
public:
	GuideImage(GameObject* _pParent);

	void Initialize() override;
	void Update()     override;
	void Draw()       override;
	void Release()    override;

private:
	int hImage_;
};