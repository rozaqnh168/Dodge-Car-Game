#include "Menu_State.h"
#include "Game.h"
#include <stdexcept>
#include <SFML/Graphics.hpp>
#include "constants.h"

using namespace sf;

Menu_State::Menu_State()
    : play(false)
{
    if (!backgroundTexture.loadFromFile("assets/menu2.png")) {
        throw std::runtime_error("Gagal memuat background menu!");
    }
    backgroundSprite.setTexture(backgroundTexture);

    if (!font.loadFromFile("assets/pixelated.ttf")) {
        throw std::runtime_error("Gagal memuat font menu!");
    }
    text.setFont(font);
    text.setString("Press Enter");
    text.setCharacterSize(24);
    text.setFillColor(sf::Color::White);

}

void Menu_State::handle_event(const sf::Event& event)
{
    // Tekan ENTER
    if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Enter)
        play = true;
}

void Menu_State::update(float dt)
{
    // Tidak perlu update logic di menu
}

void Menu_State::render(sf::RenderWindow& window)
{
    // Center background
    sf::FloatRect bgBounds = backgroundSprite.getLocalBounds();
    backgroundSprite.setOrigin(bgBounds.width / 2.f, bgBounds.height / 2.f);
    sf::Vector2u winSize = window.getSize();
    backgroundSprite.setPosition(winSize.x / 2.f, winSize.y / 2.f);
    window.draw(backgroundSprite);

    // Center text, lalu geser ke bawah tengah (misal +200 pixel dari tengah)
    auto bounds = text.getGlobalBounds();
    auto size = window.getSize();
    text.setPosition(
        (size.x - bounds.width) / 2.f,
        (size.y - bounds.height) / 2.f + 200.f // geser ke bawah, ubah 200 sesuai kebutuhan
    );
    window.draw(text);
}

int Menu_State::get_next_state() const
{
    if (play)
        return GAME_STATE;
    else
        return MENU_STATE;
}

void Menu_State::reset() {
    play = false;
}

