#include "management/StateMenu.h"
#include "management/Game.h"
#include "management/PlayState.h"

void MenuState::onEnter(Game&) {}

void MenuState::handleInput(Game& game, const sf::Event& event) {
    if (const auto* keyPressed = event.getIf<sf::Event::KeyPressed>()) {
        if (keyPressed->code == sf::Keyboard::Key::Enter) {
            game.getStateMachine().changeState(new PlayState());
        }
        if (keyPressed->code == sf::Keyboard::Key::Escape) {
            game.getWindow().close();
        }
    }
}

void MenuState::render(Game& game) {
    game.getRenderer().clear();
    game.getRenderer().drawText("DUCK HUNT", 260.f, 200.f, 48, sf::Color::Black);
    game.getRenderer().drawText("Press ENTER to start", 260.f, 300.f, 24, sf::Color::Black);
    game.getRenderer().drawText("ESC to exit", 310.f, 340.f, 20, sf::Color::Black);
    game.getRenderer().display();
}