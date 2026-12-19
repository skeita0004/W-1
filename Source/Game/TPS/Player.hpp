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
    void OnCollision(GameObject* other) override;

    void Stun();

    void StartRespawn();
    bool IsRespawning() const {return isRespawning_;}
    void SetSpawnPos(XMFLOAT3 pos);
    void Respawn();

    bool IsBlinking() const{return isBlinking_;}

    void SetPlayerID(int id){playerID_ = id;}
    int GetPlayerID() const{return playerID_;}

    void SetTeamID(int id){teamID_ = id;}
    int GetTeamID() const{return teamID_;}
private:
    void Move(float moveX, float moveZ);
    void Shot();

    bool IsHitObstacle();
    bool isHitObstacle_;


    bool isRespawning_;
    float respawnTimer_;
    float respawnTime_;
    XMFLOAT3 spawnPos_;

    bool isStun_;
    float stunTimer_;
  
    int hModel_;

    int teamID_;

    int playerID_;

    float shotTimer_;       // 射撃タイマー
    float shotInterval_;    // 射撃間隔

    // 点滅処理
    bool isBlinking_;
    float blinkTimer_;
    float blinkInterval_;
    float blinkDuration_;
    float blinkSwitchTimer;
};