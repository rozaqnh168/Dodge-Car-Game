#include "Car.h"
#include "constants.h"
#include <SFML/Graphics.hpp>
#include <stdexcept>
#include <iostream>

Car::Car(float x, float y, const std::string& textureFile, bool isEnemy)
    : isEnemy(isEnemy)
{
    if (!texture.loadFromFile(textureFile)) {
        std::cerr << "Failed to load texture: " << textureFile << std::endl;
        throw std::runtime_error("Failed to load texture: " + textureFile);
    }
    sprite.setTexture(texture);
    sf::FloatRect bounds = sprite.getGlobalBounds();
    sprite.setOrigin(bounds.width / 2, bounds.height / 2);
    sprite.setPosition(x, y);
    velocity = sf::Vector2f{0.f, 0.f};
}

void Car::move(float dx) {
    sprite.move(dx, 0.f);
}

void Car::moveLeft(float dx) {
    sprite.move(-dx, 0.f);
}

void Car::moveRight(float dx) {
    sprite.move(dx, 0.f);
}

void Car::update(float dt) {
    if (isEnemy) {
        sprite.move(0.f, 225.f * dt); 
    }
}

void Car::render(sf::RenderWindow& window) {
    window.draw(sprite);
}

sf::FloatRect Car::getBounds() const {
    return sprite.getGlobalBounds();
}

sf::Vector2f Car::getPosition() const {
    return sprite.getPosition();
}

void Car::reset(float x, float y) {
    sprite.setPosition(x, y);
    velocity = sf::Vector2f{0.f, 0.f};
}




