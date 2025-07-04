#ifndef GAME_OVER_H
#define GAME_OVER_H

#include "State.h"
#include <SFML/Graphics.hpp>

class Game_Over : public State {
public:
    Game_Over();

    void handle_event(const sf::Event& event) override;
    void update(float dt) override;
    void render(sf::RenderWindow& window) override;
    int get_next_state() const override;

    void setScore(int score);

private:
    sf::Font font;
    sf::Text gameOverText;
    sf::Text scoreText;
    sf::Text pressEnterText;
    bool goToMenu;
    int lastScore;
};

#endif // GAME_OVER_H