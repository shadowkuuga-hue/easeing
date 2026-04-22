#include "GameManager.h"
#include "GameScene.h"

GameManager::GameManager()
    : window_(sf::VideoMode(800, 600), "Animation") {

    currentScene_ = new GameScene();
    currentScene_->Initialize();
}

GameManager::~GameManager() {
    delete currentScene_;
}

void GameManager::run() {

    while (window_.isOpen()) {

        sf::Event event;
        while (window_.pollEvent(event)) {

            if (event.type == sf::Event::Closed)
                window_.close();
        }

        float dt = clock_.restart().asSeconds();

        // š Manager‚Í‰½‚àl‚¦‚È‚¢
        currentScene_->Update(dt);

        window_.clear();
        currentScene_->Draw(window_);
        window_.display();
    }
}