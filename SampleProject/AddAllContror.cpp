#include "NumberAnimationController.h"
#include <algorithm>
void NumberAnimationController::init(const std::string& c,
    const std::string& i,
    int f,
    sf::RenderWindow& window) {

    anim_.load(c, i, f);

    // ★ 最大値
    anim_.setMaxValue(100);

    // ★ 画面中央左
    float y = window.getSize().y * 0.5f;
    anim_.setPosition(20.f, y);
}

void NumberAnimationController::startNormal() {
    mode_ = AnimMode::Normal;
    value_ = 0;
    anim_.start();
}

void NumberAnimationController::startBurst() {
    mode_ = AnimMode::Burst;
    value_ = 0;
    burstTimer_ = 0.f;
    burstStarted_ = false;
    anim_.start();
}

sf::Color NumberAnimationController::getTargetColor(int v) {
    if (v >= 80) return sf::Color::Red;
    if (v >= 60) return sf::Color::Green;
    if (v >= 40) return sf::Color::Blue;
    return sf::Color::White;
}

void NumberAnimationController::updateColor(float dt) {

    sf::Color newTarget = getTargetColor(value_);

    if (newTarget != targetColor_) {
        startColor_ = currentColor_;
        targetColor_ = newTarget;
        colorTime_ = 0.f;
    }

    colorTime_ += dt;

    float t = std::min(colorTime_ / colorDuration_, 1.0f);

    currentColor_.r = startColor_.r + (targetColor_.r - startColor_.r) * t;
    currentColor_.g = startColor_.g + (targetColor_.g - startColor_.g) * t;
    currentColor_.b = startColor_.b + (targetColor_.b - startColor_.b) * t;

    anim_.setColor(currentColor_);
}

void NumberAnimationController::update(float dt) {

    // Burst遅延
    if (mode_ == AnimMode::Burst) {

        burstTimer_ += dt;

        if (!burstStarted_) {
            if (burstTimer_ > burstDelay_) {
                burstStarted_ = true;
                interval_ = 0.02f;
                anim_.setChangeDuration(0.15f);
            }
        }
    }

    // 数値更新（フレームスキップ対応）
    timer_ += dt;

    while (timer_ > interval_) {
        timer_ -= interval_;

        if (mode_ == AnimMode::Burst && !burstStarted_) continue;

        value_++;

        if (value_ > 100) {
            value_ = 100; // ★止める（ループしない）
        }

        anim_.setNumber(value_);
    }

    updateColor(dt);
    anim_.update(dt);
}

void NumberAnimationController::draw(sf::RenderWindow& window) {
    anim_.draw(window);
}