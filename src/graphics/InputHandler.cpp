#include "graphics/InputHandler.h"

InputHandler::InputHandler(sf::RenderWindow& window) : m_window(window) {}

sf::Vector2f InputHandler::getMousePosition() const {
    sf::Vector2i pixelPos = sf::Mouse::getPosition(m_window);
    return m_window.mapPixelToCoords(pixelPos);
}

bool InputHandler::isLeftMouseClicked(const sf::Event& event) const {
    if (const auto* mousePressed = event.getIf<sf::Event::MouseButtonPressed>()) {
        return mousePressed->button == sf::Mouse::Button::Left;
    }
    return false;
}

bool InputHandler::isRightMouseClicked(const sf::Event& event) const {
    if (const auto* mousePressed = event.getIf<sf::Event::MouseButtonPressed>()) {
        return mousePressed->button == sf::Mouse::Button::Right;
    }
    return false;
}

bool InputHandler::isKeyPressed(const sf::Event& event, sf::Keyboard::Key key) const {
    if (const auto* keyPressed = event.getIf<sf::Event::KeyPressed>()) {
        return keyPressed->code == key;
    }
    return false;
}

bool InputHandler::isMouseOver(const sf::FloatRect& bounds) const {
    return bounds.contains(getMousePosition());
}

bool InputHandler::isMouseDown(sf::Mouse::Button button) const {
    return sf::Mouse::isButtonPressed(button);
}

bool InputHandler::isKeyDown(sf::Keyboard::Key key) const {
    return sf::Keyboard::isKeyPressed(key);
}