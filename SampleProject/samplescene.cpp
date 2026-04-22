#include "GameScene.h"

GameScene::GameScene() {}
GameScene::~GameScene() {}

void GameScene::Initialize() {

    controller_.init("assets/change_", "assets/idle_", 10);
}

void GameScene::Update(float dt) {

    // ===== デモ用：時間でフラグON =====
    demoTimer_ += dt;

    if (demoTimer_ > 1.0f && !startNormal_) {
        startNormal_ = true;
    }

    if (demoTimer_ > 5.0f && !startBurst_) {
        startBurst_ = true;
    }

    // ===== フラグ処理 =====

    if (startNormal_ && !normalStarted_) {
        controller_.startNormal();
        normalStarted_ = true;
    }

    if (startBurst_ && !burstStarted_) {
        controller_.startBurst();
        burstStarted_ = true;
    }

    controller_.update(dt);
}

void GameScene::Draw(sf::RenderWindow& window) {

    controller_.draw(window);
}