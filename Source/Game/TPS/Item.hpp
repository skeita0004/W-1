#pragma once
#include "GameObject.hpp"

// アイテムの基底クラス
class Item : public GameObject
{
public:
    Item(GameObject* parent, const std::string& name);
    ~Item();
    void Initialize() override;
    void Update() override;
    void Draw() override;
    void Release() override;
    void OnCollision(GameObject* other) override;
private:
    int hModel_;
};