#pragma once
#include <SFML/Graphics.hpp>

struct GameFlags;

class IScene {
public:
    virtual ~IScene() = default;

    virtual void Initialize() = 0;
    virtual void Update(const GameFlags& flags, float dt) = 0;
    virtual void Draw(sf::RenderWindow& window) = 0;
};