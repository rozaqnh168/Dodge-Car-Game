#pragma once

/*
 * In this file we define some global constants.
 *
 * Please note that the problem with global variables
 * is that anyone can change them whenever which makes
 * it extremely hard to reason about your code. But for
 * constants, this is not a problem since we cannot
 * change them, and therefore they stay the same during
 * the entire execution of the program.
 */

/*
 * define the size of the window.
 */
/*int const screen_width  { 640 };
int const screen_height { 480 };
*/
/*
 * define how many fps we want our program to run in.
 */
/*double const fps { 60.0 };*/


// Ukuran jendela
const unsigned int WINDOW_WIDTH = 800;
const unsigned int WINDOW_HEIGHT = 600;

// Ukuran mobil
const float CAR_WIDTH = 450.f;
const float CAR_HEIGHT = 300.f;

// Posisi jalur (kiri jalan dimulai di x = 75)
const float ROAD_LEFT = 75.f;
const float ROAD_RIGHT = 275.f;

// Jumlah jalur jalan (opsional)
const int NUM_LANES = 5;
const float LANE_WIDTH = 50.f;

double const fps { 60.0 };

// Posisi awal player (tengah jalan)
const float PLAYER_START_X = 175.f;
const float PLAYER_START_Y = 500.f;

// Posisi spawn musuh (di atas layar)
const float ENEMY_SPAWN_Y = -100.f;