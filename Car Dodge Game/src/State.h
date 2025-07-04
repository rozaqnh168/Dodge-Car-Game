#ifndef STATE_H
#define STATE_H
#include <SFML/Graphics.hpp>
#include <string>

class State {
public:
    virtual ~State() = default;
    virtual void handle_event(const sf::Event& event) = 0;
    virtual void update(float dt) = 0;
    virtual void render(sf::RenderWindow& window) = 0;
    virtual int get_next_state() const = 0;
};
#endif