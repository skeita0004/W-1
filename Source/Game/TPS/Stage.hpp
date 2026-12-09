#pragma once
#include "GameObject.hpp"
#include "CsvReader.hpp"

class Stage : public GameObject
{
public:
	Stage(GameObject* parent);
	~Stage();
	void Initialize() override;
	void Update() override;
	void Draw() override;
	void Release() override;
private:
	void SetStageCsv();
    void CreateStage();

    int hModel_;

	CsvReader* csv_;

	int rows_;
	int columns_;

	float mapSize_;
};