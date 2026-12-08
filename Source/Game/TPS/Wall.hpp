#pragma once
#include "GameObject.hpp"

class Wall : public GameObject
{
public:
	Wall(GameObject* parent);
	~Wall();
    void Initialize() override;
    void Update() override;
	void Draw() override;
	void Release() override;
private:
	int hModel_;
};