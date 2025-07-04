#ifndef GAME_STATE_H
#define GAME_STATE_H

#include "Game.h"
#include "State.h"
#include "Car.h"
#include <SFML/Graphics.hpp>
#include <vector>
#include <memory>
#include <string>


class Game_State : public State {
public:
    Game_State();
    void handle_event(const sf::Event& event) override;
    void update(float dt) override;
    void render(sf::RenderWindow& window) override;
    int get_next_state() const override;
    bool is_game_over() const;
    int getScore() const { return score; }
    void reset();

private:
    void handle_input();
    void spawn_enemy();
    void check_collision();
    void cleanup_enemies();

    std::vector<sf::Texture> loadedRoadTextures;
    sf::Sprite backgroundSprite1, backgroundSprite2;
    int currentRoadIdx = 0;
    float roadScrollSpeed = 125.f; 
    float roadChangeTimer = 10.f;
    float roadChangeInterval = 10.f; 
    float difficultyTimer = 0.f;
    float difficultyInterval = 10.f;     
    float enemySpeedMultiplier = 1.f;
    float spawnIntervalMin = 0.3f; 

    Car player;
    std::vector<std::unique_ptr<Car>> enemies;
    sf::Font font;
    sf::Text scoreText;
    float deltaTime;
    float spawnTimer, spawnInterval, scoreTimer;
    int score;
    bool gameOver;
    float roadLeft = 250.f, roadRight = 550.f;
    int numLanes = 4;
    int laneWidth = 75.f;
};

#endif 