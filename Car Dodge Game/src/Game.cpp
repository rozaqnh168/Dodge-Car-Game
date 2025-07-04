#include "constants.h"
#include "Game.h"
#include "Menu_State.h"
#include "Game_State.h"
#include "Game_Over.h"
#include <iostream>

using namespace sf;
using namespace std;


const int MENU_STATE = 0;
const int GAME_STATE = 1;
const int GAME_OVER_STATE = 2;

Game::Game(std::string const& title, unsigned width, unsigned height)
    : window{ VideoMode{ width, height }, title, Style::Titlebar | Style::Close },
      current_state{ MENU_STATE },
      running{ true }
{
    states.insert(std::make_pair(MENU_STATE, std::make_unique<Menu_State>()));
    states.insert(std::make_pair(GAME_STATE, std::make_unique<Game_State>()));
    states.insert(std::make_pair(GAME_OVER_STATE, std::make_unique<Game_Over>()));
}

void Game::start()
{
    sf::Clock clock;

    while (running)
    {
        handle_events();

        float dt = clock.restart().asSeconds();
        states.at(current_state)->update(dt);

        int next_state = states.at(current_state)->get_next_state();

        if (current_state == GAME_STATE && next_state == GAME_OVER_STATE) {
            int score = static_cast<Game_State*>(states.at(GAME_STATE).get())->getScore();
            static_cast<Game_Over*>(states.at(GAME_OVER_STATE).get())->setScore(score);
        }

        window.clear();
        states.at(current_state)->render(window);
        window.display();

        if (next_state != current_state) {
            if (current_state == GAME_OVER_STATE && next_state == MENU_STATE) {
                static_cast<Game_State*>(states.at(GAME_STATE).get())->reset();
                static_cast<Menu_State*>(states.at(MENU_STATE).get())->reset();
            }
            current_state = next_state;
        }
    }
}

void Game::handle_events()
{
    sf::Event event;
    while (window.pollEvent(event))
    {
        if (event.type == Event::Closed)
            running = false;
        else
            states.at(current_state)->handle_event(event);
    }
}

void Game::delay(sf::Clock& clock) const
{
    float frameTime = 1.0f / fps;
    float elapsed = clock.getElapsedTime().asSeconds();
    if (elapsed < frameTime)
        sf::sleep(sf::seconds(frameTime - elapsed));
}