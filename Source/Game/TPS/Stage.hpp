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

	// キル数を加算
	void AddKill(int teamID)
	{
		if (teamID < 0 || teamID >= 2)
			return;

		teamKills_[teamID]++;
	}

	// キル数を取得
	int GetKillCount(int teamID) const
	{
		if (teamID < 0 || teamID >= 2)
			return 0;

		return teamKills_[teamID];
	}

private:
	void SetStageCsv();
    void CreateStage();

    int hModel_;

	CsvReader* csv_;

	int rows_;
	int columns_;

	float mapSize_;

	// チーム別キル数
	inline static int teamKills_[2] = {0, 0};
};