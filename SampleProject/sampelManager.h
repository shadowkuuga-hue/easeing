#pragma once
#include <SFML/Graphics.hpp>
#include "IScene.h"

class GameManager {
public:
    GameManager();
    ~GameManager();

    void run();

private:
    sf::RenderWindow window_;
    sf::Clock clock_;

    IScene* currentScene_ = nullptr;
};