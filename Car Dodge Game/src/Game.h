#ifndef GAME_H
#define GAME_H

#include <SFML/Graphics.hpp>
#include <map>
#include <string>
#include <memory>
#include "State.h"


extern const int MENU_STATE ;
extern const int GAME_STATE ;
extern const int GAME_OVER_STATE ;

class Game {
public:
    Game(std::string const& title, unsigned width, unsigned height);
    void start();

private:
    void handle_events();
    void delay(sf::Clock& clock) const;

    sf::RenderWindow window;
    std::map<int, std::unique_ptr<State>> states;

    int current_state;
    bool running;
    const float fps = 60.f;
};

#endif 

