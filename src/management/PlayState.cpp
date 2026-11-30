#include "management/PlayState.h"
#include "management/Game.h"
#include "management/StateMenu.h"
#include <iostream>
#include <string>

void PlayState::onEnter(Game& game) {
    m_logic = GameLogic();
    m_gameOverTimer = 0.f;
    game.getWindow().setMouseCursorVisible(false);

    if (m_music.openFromFile("assets/sounds/music.wav")) {
        m_music.setLooping(true);
        m_music.play();
    } else {
        std::cerr << "[PlayState Warning] Failed to load music: assets/sounds/music.ogg" << std::endl;
    }
}

void PlayState::onExit(Game& game) {
    m_music.stop();
    game.getWindow().setMouseCursorVisible(true);
}

void PlayState::handleInput(Game& game, const sf::Event& event) {
    if (const auto* keyPressed = event.getIf<sf::Event::KeyPressed>()) {
        if (keyPressed->code == sf::Keyboard::Key::Escape) {
            game.getStateMachine().changeState(new MenuState());
            return;
        }
    }

    if (event.getIf<sf::Event::MouseMoved>()) {
        sf::Vector2f mousePos = game.getMousePosition();
        m_logic.handleMouseMoved(mousePos.x, mousePos.y);
    }

    if (const auto* mousePressed = event.getIf<sf::Event::MouseButtonPressed>()) {
        if (mousePressed->button == sf::Mouse::Button::Left) {
            sf::Vector2f mousePos = game.getMousePosition();
            m_logic.handleMouseMoved(mousePos.x, mousePos.y);
            m_logic.handleMouseClick(mousePos.x, mousePos.y);
        }
    }
}

void PlayState::update(Game& game, float deltaTime) {
    sf::Vector2f mousePos = game.getMousePosition();
    m_logic.handleMouseMoved(mousePos.x, mousePos.y);

    if (!m_logic.isGameOver()) {
        m_logic.update(deltaTime);
    } else {
        m_gameOverTimer += deltaTime;
        if (m_gameOverTimer >= 2.f) {
            game.getStateMachine().changeState(new MenuState());
        }
    }
}

void PlayState::render(Game& game) {
    Renderer& renderer = game.getRenderer();
    renderer.clear();
    renderer.drawBackground("background");

    m_logic.draw(game.getWindow());

    renderer.drawText("Score: " + std::to_string(m_logic.getScore()), 20.f, 15.f, 24, sf::Color::Black);
    renderer.drawText("Lives: " + std::to_string(m_logic.getLives()), 20.f, 45.f, 24, sf::Color::Black);

    if (m_logic.isGameOver()) {
        renderer.drawText("GAME OVER", 260.f, 260.f, 48, sf::Color::Red);
    }

    renderer.display();
}