#include "Game_Over.h"
#include "constants.h"
#include <sstream>
#include <stdexcept>
#include <iostream> 

Game_Over::Game_Over()
    : goToMenu(false), lastScore(0)
{
    if (!font.loadFromFile("assets/pixelated.ttf")) {
        throw std::runtime_error("Gagal memuat font untuk Game Over!");
    }

    gameOverText.setFont(font);
    gameOverText.setString("GAME OVER");
    gameOverText.setCharacterSize(48);
    gameOverText.setFillColor(sf::Color::Red);
    sf::FloatRect bounds = gameOverText.getLocalBounds();
    gameOverText.setOrigin(bounds.width / 2.f, bounds.height / 2.f);
    gameOverText.setPosition(WINDOW_WIDTH / 2.f, WINDOW_HEIGHT / 2.f - 60);

    scoreText.setFont(font);
    scoreText.setCharacterSize(32);
    scoreText.setFillColor(sf::Color::White);
}

void Game_Over::setScore(int score) {
    std::stringstream ss;
    ss << "Score: " << score;
    scoreText.setString(ss.str());
    sf::FloatRect bounds = scoreText.getLocalBounds();
    scoreText.setOrigin(bounds.width / 2.f, 0);
    scoreText.setPosition(WINDOW_WIDTH / 2.f, WINDOW_HEIGHT / 2.f);

    pressEnterText.setFont(font);
    pressEnterText.setString("Press Enter to menu and Restart");
    pressEnterText.setCharacterSize(28);
    pressEnterText.setFillColor(sf::Color::White);
    sf::FloatRect enterBounds = pressEnterText.getLocalBounds();
    pressEnterText.setOrigin(enterBounds.width / 2.f, 0);
    pressEnterText.setPosition(WINDOW_WIDTH / 2.f, WINDOW_HEIGHT / 2.f + 120.f);

    goToMenu = false;
}

void Game_Over::handle_event(const sf::Event& event)
{
    if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Enter) {
        goToMenu = true;
    }
}

void Game_Over::update(float dt){}

void Game_Over::render(sf::RenderWindow& window)
{
    window.clear(sf::Color::Black);
    window.draw(gameOverText);
    window.draw(scoreText);
    window.draw(pressEnterText);
}

int Game_Over::get_next_state() const
{
    if (goToMenu)
        return 0; 
    return 2;     
}