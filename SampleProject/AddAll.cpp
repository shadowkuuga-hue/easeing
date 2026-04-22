#include "NumberAnimation.h"
#include <algorithm>

void NumberAnimation::load(const std::string& changePath,
    const std::string& idlePath,
    int frameCount) {

    for (int i = 0; i < frameCount; i++) {
        sf::Texture c, iTex;
        c.loadFromFile(changePath + std::to_string(i) + ".png");
        iTex.loadFromFile(idlePath + std::to_string(i) + ".png");

        changeTex_.push_back(c);
        idleTex_.push_back(iTex);
    }

    digits_.resize(3);
}

void NumberAnimation::start() {
    running_ = true;
}

void NumberAnimation::setNumber(int value) {
    currentNumber_ = value;
    updateDigits(currentNumber_);
}

void NumberAnimation::setColor(const sf::Color& color) {
    currentColor_ = color;
}

void NumberAnimation::setChangeDuration(float v) {
    changeDuration_ = v;
}

void NumberAnimation::update(float dt) {

    if (!running_) return;

    for (auto& d : digits_) {

        if (d.active) {
            d.changeTime += dt;

            if (d.changeTime >= changeDuration_) {
                d.active = false;
                d.changeTime = 0.f;
            }
        }
        else {
            d.idleTime += dt;

            if (d.idleTime >= idleDuration_) {
                d.idleTime = 0.f;
            }
        }
    }
}

void NumberAnimation::updateDigits(int newValue) {

    int newDigits[3] = {
        newValue / 100,
        (newValue / 10) % 10,
        newValue % 10
    };

    for (int i = 2; i >= 0; i--) {
        if (newDigits[i] != digits_[i].value) {

            digits_[i].active = true;
            digits_[i].changeTime = 0.f;

            for (int j = i - 1; j >= 0; j--) {
                digits_[j].active = true;
                digits_[j].changeTime = 0.f;
            }
            break;
        }
    }

    for (int i = 0; i < 3; i++) {
        digits_[i].value = newDigits[i];
    }
}

void NumberAnimation::draw(sf::RenderWindow& window) {

    float baseX = 100.f;

    for (int i = 0; i < 3; i++) {

        sf::Sprite sprite;

        if (digits_[i].active) {
            float t = digits_[i].changeTime / changeDuration_;
            t = std::min(t, 1.0f);

            float eased = ApplyEase(t, EaseType::EaseOut);

            int frame = static_cast<int>(eased * (changeTex_.size() - 1));
            sprite.setTexture(changeTex_[frame]);
        }
        else {
            float t = digits_[i].idleTime / idleDuration_;
            int frame = static_cast<int>(t * (idleTex_.size() - 1));
            sprite.setTexture(idleTex_[frame]);
        }

        sprite.setColor(currentColor_);
        sprite.setPosition(baseX + i * 80.f, 200.f);
        window.draw(sprite);
    }
}