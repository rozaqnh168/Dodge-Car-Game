#ifndef CAR_H
#define CAR_H

#include <SFML/Graphics.hpp>
#include <string>

class Car {
public:
    Car(float x, float y, const std::string& textureFile, bool isEnemy = false);

    void move(float dx);
    void moveLeft(float dx);
    void moveRight(float dx);
    void update(float dt);
    void render(sf::RenderWindow& window);
    void reset(float x, float y);
   

    sf::FloatRect getBounds() const;
    sf::Vector2f getPosition() const;

private:
    sf::Texture texture;
    sf::Sprite sprite;
    sf::Vector2f velocity;
    bool isEnemy;
};

#endif // CAR_H

