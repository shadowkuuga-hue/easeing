#pragma once
#include "IScene.h"
#include "NumberAnimationController.h"

class GameScene : public IScene {
public:
    GameScene();
    ~GameScene() override;

    void Initialize() override;
    void Update(float dt) override;
    void Draw(sf::RenderWindow& window) override;

private:
    NumberAnimationController controller_;

    // ★ Scene内でフラグ管理
    bool startNormal_ = false;
    bool startBurst_ = false;

    bool normalStarted_ = false;
    bool burstStarted_ = false;

    float demoTimer_ = 0.f; // デモ用
};