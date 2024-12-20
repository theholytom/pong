//
// Created by Tom Holý on 19.12.2024.
//

#include "Game.hpp"

constexpr size_t BOARD_WIDTH = 10;
constexpr size_t BOARD_HEIGHT = 10;

Game::Game(): board(BOARD_WIDTH, BOARD_HEIGHT) {
}

Game::~Game() {

}


void Game::start() {
    system("open -a Terminal PCC_semestral_project");
}

