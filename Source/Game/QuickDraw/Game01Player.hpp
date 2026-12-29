
#pragma once

#include "GameObject.hpp"
#include <string>

class Game01Player : public GameObject
{
public:
    Game01Player(
        GameObject* parent,
        const std::string& modelPath,
        float posX,
        float posZ,
        float rotateY
    );

    void Initialize() override;
    void Update() override;
    void Draw() override;
    void Release() override;

    //倒れた状態にする
    void SetFallen(bool fallen);
    bool IsModelLoaded() const { return hModel_ >= 0; }
    int GetModelHandle() const { return hModel_; }
    int GetMeshPartCount() const;
    int GetTriangleCount() const;
    bool IsIdleAnimationLoaded() const { return idleAnimationLoaded_; }
    XMFLOAT3 GetModelScale() const { return transform_.scale; }
    XMFLOAT3 GetModelSize() const;
    void SetDebugWireframe(bool enabled) { debugWireframe_ = enabled; }
    void SetRotationOffset(float pitch, float yaw)
    {
        transform_.rotate.x = pitch;
        transform_.rotate.y = defaultRotateY_ + yaw;
    }

private:
    int hModel_ = -1;
    std::string modelPath_;
    float defaultRotateY_ = 0.0f;
    bool isFallen_ = false;
    bool idleAnimationLoaded_ = false;
    bool debugWireframe_ = false;

};
