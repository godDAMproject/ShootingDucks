#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include "management/GameState.h"
#include "logic/GameLogic.h"

class PlayState : public IGameState {
public:
    void onEnter(Game& game) override;
    void onExit(Game& game) override;
    void handleInput(Game& game, const sf::Event& event) override;
    void update(Game& game, float deltaTime) override;
    void render(Game& game) override;

private:
    GameLogic m_logic;
    sf::Music m_music;
    float m_gameOverTimer = 0.f;
};