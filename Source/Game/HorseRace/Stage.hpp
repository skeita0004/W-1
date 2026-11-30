#pragma once
#include "GameObject.hpp"
#include "Horse.hpp"
#include "Obstacle.hpp"

#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <vector>


class Stage : public GameObject
{
public:
	Stage(GameObject* parent);
	void Initialize() override;
	void Update() override;
	void Draw() override;
	void Release() override;

private:
	int hModel_;

	int widthCount_ = 10;
	int lengthCount_ = 200;

	float tileSize_ = 200.0f;

	std::vector<XMFLOAT3> floors;

	Horse* horse_;

	std::vector<Obstacle*> obs;

    // 二次元配列の縦横
    static const int columns = 24;
    static const int rows = 10;
	int obstacleMap[columns][rows];

	
	void CreateObstacleMap();
    void CreateObstacles();
};