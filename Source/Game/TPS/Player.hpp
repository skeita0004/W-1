#pragma once
#include "GameObject.hpp"

class Player : public GameObject
{
public:
    Player(GameObject* parent);
    ~Player();

    void Initialize() override;
    void Update() override;
    void Draw() override;
    void Release() override;

    void SetPlayerID(int id){playerID_ = id;}
    int GetPlayerID() const{return playerID_;}

    void SetTeamID(int id){teamID_ = id;}
    int GetTeamID() const{return teamID_;}
private:
    void Move(float moveX, float moveZ);
    void Shot();
  
    int hModel_;

    int teamID_;

    int playerID_;
};