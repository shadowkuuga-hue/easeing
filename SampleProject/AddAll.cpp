#include "NumberAnimation.h"
#include <algorithm>

void NumberAnimation::load(const std::string& c,
    const std::string& i,
    int f) {

    changeTex_.reserve(f);
    idleTex_.reserve(f);

    for (int n = 0; n < f; n++) {
        sf::Texture ct, it;
        ct.loadFromFile(c + std::to_string(n) + ".png");
        it.loadFromFile(i + std::to_string(n) + ".png");

        changeTex_.push_back(std::move(ct));
        idleTex_.push_back(std::move(it));
    }

    digits_.resize(3);
}

void NumberAnimation::start() {
    running_ = true;
}

void NumberAnimation::setNumber(int value) {

    value = std::max(0, std::min(maxValue_, value));

    currentNumber_ = value;
    updateDigits(currentNumber_);
}

void NumberAnimation::setColor(const sf::Color& color) {
    currentColor_ = color;
}

void NumberAnimation::setChangeDuration(float v) {
    changeDuration_ = std::max(0.01f, v);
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
void NumberAnimation::setMaxValue(int max) {
    maxValue_ = std::max(1, max);
}

void NumberAnimation::setPosition(float x, float y) {
    posX_ = x;
    posY_ = y;
}
void NumberAnimation::draw(sf::RenderWindow& window) {

    float digitWidth = 80.f;
    float totalWidth = digitWidth * digits_.size();

    // ★ 左端寄せ（少し余白）
    float baseX = posX_;

    // ★ 縦中央
    float baseY = posY_;

    for (int i = 0; i < digits_.size(); i++) {

        sf::Sprite sprite;

        if (digits_[i].active) {
            float t = digits_[i].changeTime / changeDuration_;
            t = std::min(t, 1.0f);

            int frame = static_cast<int>(t * (changeTex_.size() - 1));
            sprite.setTexture(changeTex_[frame]);
        }
        else {
            float t = digits_[i].idleTime / idleDuration_;
            int frame = static_cast<int>(t * (idleTex_.size() - 1));
            sprite.setTexture(idleTex_[frame]);
        }

        sprite.setColor(currentColor_);

        sprite.setPosition(
            baseX + i * digitWidth,
            baseY
        );

        window.draw(sprite);
    }
}