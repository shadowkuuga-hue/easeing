#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>

class NumberAnimation {
public:
    void load(const std::string& changePath,
        const std::string& idlePath,
        int frameCount);

    void start();

    void update(float dt);
    void draw(sf::RenderWindow& window);

    void setNumber(int value);
    void setColor(const sf::Color& color);
    void setChangeDuration(float v);

    // Åö í«â¡
    void setMaxValue(int max);
    void setPosition(float x, float y);

private:
    struct Digit {
        int value = 0;
        bool active = false;
        float changeTime = 0.f;
        float idleTime = 0.f;
    };

    std::vector<sf::Texture> changeTex_;
    std::vector<sf::Texture> idleTex_;
    std::vector<Digit> digits_;

    int currentNumber_ = 0;
    int maxValue_ = 100; // Åöí«â¡

    float changeDuration_ = 0.25f;
    float idleDuration_ = 1.0f;

    bool running_ = false;
    sf::Color currentColor_ = sf::Color::White;

    // Åö à íu
    float posX_ = 20.f;
    float posY_ = 300.f;

private:
    void updateDigits(int newValue);
};