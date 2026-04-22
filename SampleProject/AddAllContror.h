#pragma once
#include "NumberAnimation.h"

enum class AnimMode {
    None,
    Normal,
    Burst
};

class NumberAnimationController {
public:
    void init(const std::string& c,
        const std::string& i,
        int f);

    void startNormal();
    void startBurst();

    void update(float dt);
    void draw(sf::RenderWindow& window);

private:
    NumberAnimation anim_;

    AnimMode mode_ = AnimMode::None;

    int value_ = 0;

    float timer_ = 0.f;
    float interval_ = 0.1f;

    float burstDelay_ = 1.5f;
    float burstTimer_ = 0.f;
    bool burstStarted_ = false;

    // êFï‚ä‘ÅièCê≥î≈Åj
    sf::Color currentColor_ = sf::Color::White;
    sf::Color startColor_ = sf::Color::White;
    sf::Color targetColor_ = sf::Color::White;

    float colorTime_ = 0.f;
    float colorDuration_ = 0.3f;

private:
    void updateColor(float dt);
    sf::Color getTargetColor(int v);
};