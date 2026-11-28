#include "logic/Hunter.h"
#include "graphics/AssetManager.h"

Hunter::Hunter() {
    x = 400.f;  // центр экрана
    y = 300.f;
}

void Hunter::update(float deltaTime) {
    (void)deltaTime;
    // Плавное следование за мышью (интерполяция)
}

void Hunter::draw(sf::RenderWindow& window) const {
    AssetManager& assets = AssetManager::instance();
    if (assets.hasTexture("crosshair")) {
        const sf::Texture& tex = assets.getTexture("crosshair");
        sf::Vector2u texSize = tex.getSize();

        if (texSize.x > 0 && texSize.y > 0) {
            sf::Sprite sprite(tex);
            sprite.setOrigin(sf::Vector2f{
                static_cast<float>(texSize.x) / 2.f,
                static_cast<float>(texSize.y) / 2.f
            });
            sprite.setScale(sf::Vector2f{
                size / static_cast<float>(texSize.x),
                size / static_cast<float>(texSize.y)
            });
            sprite.setPosition(sf::Vector2f{x, y});
            window.draw(sprite);
            return;
        }
    }

    // Резервная отрисовка прицела как перекрестия
    sf::CircleShape outer(size / 2.f);
    outer.setFillColor(sf::Color::Transparent);
    outer.setOutlineColor(sf::Color::Red);
    outer.setOutlineThickness(2.f);
    outer.setPosition(sf::Vector2f{x - size / 2.f, y - size / 2.f});
    window.draw(outer);

    // Центральная точка
    sf::CircleShape center(3.f);
    center.setFillColor(sf::Color::Red);
    center.setPosition(sf::Vector2f{x - 3.f, y - 3.f});
    window.draw(center);
}

void Hunter::setMousePosition(float mouseX, float mouseY) {
    // Плавное движение: прицел догоняет мышь
    x += (mouseX - x) * 0.3f;
    y += (mouseY - y) * 0.3f;
}

Bullet Hunter::shoot(float targetX, float targetY) const {
    return Bullet(x, y, targetX, targetY);
}