#pragma once
#include "GameObject.hpp"

class Bullet : public GameObject
{
public:
    Bullet(GameObject* parent);
    ~Bullet();

    void Initialize() override;
    void Update() override;
    void Draw() override;
    void Release() override;
    void OnCollision(GameObject* other) override;

    void SetPlayerPos(const Transform& playerTransform);

    void SetPlayerID(int id)
    {
        playerID_ = id;
    }

    int GetPlayerID() const
    {
        return playerID_;
    }


    void SetTeamID(int id)
    {
        teamID_ = id;
    }

    int GetTeamID() const
    {
        return teamID_;
    }
private:
    int hModel_;

    XMFLOAT3 dir_;
    float speed_;

    int playerID_;

    int  teamID_;
};