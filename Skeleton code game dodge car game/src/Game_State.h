#ifndef GAME_STATE_H
#define GAME_STATE_H

#include "Game.h"
#include "State.h"
#include "Car.h"
#include <SFML/Graphics.hpp>
#include <vector>
#include <memory>
#include <string>

/*
 * This class represents the "game".
 *
 * It is a simple program where a ball appears wherever
 * the user has clicked with the mouse. This ball
 * is assigned a random velocity and will begin moving
 * according to that velocity.
 *
 * This class serves as an example of a state, but also
 * of how the various functions of the State class can
 * be used to get moving objects in the game.
 *
 * It also demonstrates how to remove objects from
 * the game in a safe way, as to avoid memory leaks.
 */
/*class Game_State : public State*/
//{
//public:

    //Game_State () = default;

    //void handle_event (sf::Event event) override;
    //void update () override;
    //void render (sf::RenderTarget & target) override;
    //virtual int get_next_state() override;


/*private:
    bool end_game{false};*/

    /*
     * Remove all balls which are no longer visible on the
     * screen.
     */
    /*void cleanup ();*/


    
     //* A collection which contains all balls that are currently
     //* visible on the screen (see Ball.h).
     
    /*std::vector<Ball> balls { };*/

/*/};*/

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
    float roadScrollSpeed = 125.f; // pixel per detiks
    float roadChangeTimer = 10.f;
    float roadChangeInterval = 10.f; // ganti setiap 5 detik
    float difficultyTimer = 0.f;
    float difficultyInterval = 10.f;     // setiap 10 detik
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

#endif // GAME_STATE_H