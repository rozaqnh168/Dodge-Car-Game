#ifndef MENU_STATE_H
#define MENU_STATE_H

#include <SFML/Graphics.hpp>
#include "State.h"
#include <string>

class Menu_State : public State
{
public:
    Menu_State();
    void handle_event(const sf::Event& event) override;
    void update(float dt) override;
    void render(sf::RenderWindow& window) override;
    int get_next_state() const override;
    void reset() ;

private:
    bool play;
    sf::Text text;
    sf::Font font;
    sf::Texture backgroundTexture;
    sf::Sprite backgroundSprite;
};

#endif // MENU_STATE_H