#include "Game_State.h"
#include "constants.h"
#include <SFML/Graphics.hpp>
#include <iostream>
#include <ctime>
#include <cstdlib>
#include <algorithm>
#include <memory>
#include <sstream>

using namespace sf;

// Daftar texture musuh
const std::vector<std::string> enemyTextures = {
    "assets/car.png",
    "assets/cars1.png",
    "assets/cars3.png",
    "assets/cars4.png",
    "assets/cars5.png",
    "assets/cars6.png",
    "assets/cars7.png",
    "assets/cars8.png",
};

// Daftar texture jalan
const std::vector<std::string> roadTextures = {
    "assets/road_1.png",
    "assets/road_2.png",
    "assets/road_3.png",
    "assets/road_5.png"
};

Game_State::Game_State()
    : player(400.f, 500.f, "assets/cars2.png", false),
      deltaTime(0.f),
      spawnTimer(0.f),
      spawnInterval(1.25f),
      scoreTimer(0.f),
      score(0),
      gameOver(false),
      roadLeft(250.f),
      roadRight(550.f),
      numLanes(4),
      laneWidth(75.f)
{
    std::srand(static_cast<unsigned>(std::time(nullptr)));
    // Load semua texture jalan
    for (const auto& path : roadTextures) {
        sf::Texture tex;
        if (!tex.loadFromFile(path)) {
            throw std::runtime_error("Gagal memuat " + path);
        }
        loadedRoadTextures.push_back(tex);
    }

    // Set sprite awal
    backgroundSprite1.setTexture(loadedRoadTextures[0]);
    backgroundSprite2.setTexture(loadedRoadTextures[0]);

    sf::Vector2u bgSize = loadedRoadTextures[0].getSize();
    backgroundSprite1.setOrigin(bgSize.x / 2.f, bgSize.y / 2.f);
    backgroundSprite2.setOrigin(bgSize.x / 2.f, bgSize.y / 2.f);

    backgroundSprite1.setPosition(WINDOW_WIDTH / 2.f, WINDOW_HEIGHT / 2.f);
    backgroundSprite2.setPosition(WINDOW_WIDTH / 2.f, WINDOW_HEIGHT / 2.f - (float)bgSize.y);

    if (!font.loadFromFile("assets/ARIAL.ttf")) {
        throw std::runtime_error("Gagal memuat font skor!");
    }
    scoreText.setFont(font);
    scoreText.setCharacterSize(24);
    scoreText.setFillColor(sf::Color::White);
    scoreText.setPosition(10.f, 10.f);
    scoreText.setString("Score: 0");
}

void Game_State::handle_input()
{
    float dx = 200.f * deltaTime;
    float px = player.getPosition().x;
    float halfCar = player.getBounds().width / 2.f;

    // Batas kiri
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left)) {
        if (px - dx - halfCar >= roadLeft)
            player.move(-dx);
        else
            player.move(roadLeft - (px - halfCar)); // snap ke batas
    }
    // Batas kanan
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right)) {
        if (px + dx + halfCar <= roadRight)
            player.move(dx);
        else
            player.move(roadRight - (px + halfCar)); // snap ke batas
    }
}

void Game_State::handle_event(const sf::Event& event)
{
    // Tidak ada event khusus
}

void Game_State::update(float dt)
{
    if (gameOver) return;
    deltaTime = dt;
    handle_input();
    for (auto& enemy : enemies)
        enemy->update(dt);

    spawnTimer += dt;
    if (spawnTimer >= spawnInterval) {
        spawn_enemy();
        spawnTimer = 0.f;
    }

    check_collision();
    cleanup_enemies();

    // Update skor setiap 1 detik
    scoreTimer += dt;
    if (scoreTimer >= 1.f) {
        score += 10;
        scoreTimer = 0.f;
        std::stringstream ss;
        ss << "Score: " << score;
        scoreText.setString(ss.str());
    }

    // Scroll background jalan
    float moveY = roadScrollSpeed * dt;
    backgroundSprite1.move(0, moveY);
    backgroundSprite2.move(0, moveY);

    sf::Vector2u bgSize = loadedRoadTextures[0].getSize();

    // Jika backgroundSprite1 keluar dari bawah window, pindahkan ke atas backgroundSprite2
    if (backgroundSprite1.getPosition().y - bgSize.y / 2.f >= WINDOW_HEIGHT) {
        backgroundSprite1.setPosition(
            WINDOW_WIDTH / 2.f,
            backgroundSprite2.getPosition().y - (float)bgSize.y
        );
    }

    // Jika backgroundSprite2 keluar dari bawah window, pindahkan ke atas backgroundSprite1
    if (backgroundSprite2.getPosition().y - bgSize.y / 2.f >= WINDOW_HEIGHT) {
        backgroundSprite2.setPosition(
            WINDOW_WIDTH / 2.f,
            backgroundSprite1.getPosition().y - (float)bgSize.y
        );
    }

    // Timer ganti jalan
    roadChangeTimer += dt;
    if (roadChangeTimer >= roadChangeInterval) {
        roadChangeTimer = 0.f;
        currentRoadIdx = (currentRoadIdx + 1) % loadedRoadTextures.size();
        backgroundSprite1.setTexture(loadedRoadTextures[currentRoadIdx]);
        backgroundSprite2.setTexture(loadedRoadTextures[currentRoadIdx]);
    }
    difficultyTimer += dt;
    if (difficultyTimer >= difficultyInterval) {
        difficultyTimer = 0.f;

        // Tambah kecepatan musuh
        enemySpeedMultiplier += 0.1f;

        // Kurangi waktu spawn musuh, tapi tidak boleh lebih kecil dari batas minimum
        spawnInterval = std::max(spawnInterval - 0.1f, spawnIntervalMin);

        std::cout << "Difficulty increased! Speed x" << enemySpeedMultiplier
                  << ", spawn interval: " << spawnInterval << "s\n";
    }
}

void Game_State::render(sf::RenderWindow& window)
{
    window.draw(backgroundSprite1);
    window.draw(backgroundSprite2);
    player.render(window);
    for (auto& enemy : enemies)
        enemy->render(window);
    window.draw(scoreText);
}

void Game_State::spawn_enemy() {
    int lane = std::rand() % numLanes;
    float xPos = roadLeft + laneWidth * lane + laneWidth / 2.f;
    // Pilih texture acak
    int texIdx = std::rand() % enemyTextures.size();
    enemies.push_back(std::make_unique<Car>(xPos, -100.f, enemyTextures[texIdx], true));
}

void Game_State::check_collision() {
    for (auto& enemy : enemies) {
        if (enemy->getBounds().intersects(player.getBounds())) {
            gameOver = true;
            break;
        }
    }
}

void Game_State::cleanup_enemies() {
    enemies.erase(
        std::remove_if(enemies.begin(), enemies.end(),
            [](const std::unique_ptr<Car>& enemy) {
                return enemy->getPosition().y > 600.f;
            }),
        enemies.end());
}

bool Game_State::is_game_over() const
{
    return gameOver;
}

int Game_State::get_next_state() const {
    if (gameOver) return GAME_OVER_STATE;
    return GAME_STATE;
}

void Game_State::reset() {
    enemies.clear();
    score = 0;
    scoreText.setString("Score: 0");
    gameOver = false;
    spawnTimer = 0.f;
    scoreTimer = 0.f;
    player.reset(400.f, 500.f);
    difficultyTimer = 0.f;
    enemySpeedMultiplier = 1.f;
    spawnInterval = 1.25f; 
}