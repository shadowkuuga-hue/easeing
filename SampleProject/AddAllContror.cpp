#include "NumberAnimationController.h"

void NumberAnimationController::init(const std::string& c,
    const std::string& i,
    int f) {
    anim_.load(c, i, f);
}

void NumberAnimationController::startNormal() {
    mode_ = AnimMode::Normal;
    anim_.start();
}

void NumberAnimationController::startBurst() {
    mode_ = AnimMode::Burst;
    burstStarted_ = false;
    burstTimer_ = 0.f;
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
        targetColor_ = newTarget;
        colorTime_ = 0.f;
    }

    colorTime_ += dt;
    float t = std::min(colorTime_ / 0.3f, 1.0f);
    t = ApplyEase(t, EaseType::EaseOut);

    currentColor_.r = currentColor_.r + (targetColor_.r - currentColor_.r) * t;
    currentColor_.g = currentColor_.g + (targetColor_.g - currentColor_.g) * t;
    currentColor_.b = currentColor_.b + (targetColor_.b - currentColor_.b) * t;

    anim_.setColor(currentColor_);
}

void NumberAnimationController::update(float dt) {

    if (mode_ == AnimMode::Burst) {

        burstTimer_ += dt;

        if (!burstStarted_) {
            if (burstTimer_ > burstDelay_) {
                burstStarted_ = true;
                interval_ = 0.02f;
                anim_.setChangeDuration(0.15f);
            }
            return;
        }
    }

    timer_ += dt;

    if (timer_ > interval_) {
        timer_ = 0.f;
        value_ = (value_ + 1) % 1000;
        anim_.setNumber(value_);
    }

    updateColor(dt);
    anim_.update(dt);
}

void NumberAnimationController::draw(sf::RenderWindow& window) {
    anim_.draw(window);
}