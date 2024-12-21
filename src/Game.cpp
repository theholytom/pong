//
// Created by Tom Holý on 19.12.2024.
//

#include "Game.hpp"

#include <iostream>
#include <unistd.h>
#include <termios.h>
#include <condition_variable>
#include <sys/select.h>
#include <ncurses.h>
#include <chrono>

constexpr size_t BOARD_WIDTH = 70;
constexpr size_t BOARD_HEIGHT = 16;

Game::Game(): board(BOARD_WIDTH, BOARD_HEIGHT), isRunning(false) {
}

Game::~Game() = default;

Board& Game::getBoard() {
    return board;
}

void Game::input(char input) {
    if (input == 'w') {
        board.getPlayers().first.moveUp();
    }
    if (input == 's') {
        board.getPlayers().first.moveDown();
    }
    if (input == 'o') {
        board.getPlayers().second.moveUp();
    }
    if (input == 'l') {
        board.getPlayers().second.moveDown();
    }
    if (input == 'r') {
        board.resetBoard();
    }
    if (input == 'q') {
        stop();
    }
}

void Game::run() {
    initscr();    // Initialize ncurses mode
    cbreak();     // Disable line buffering
    noecho();     // Don't echo keypresses to the terminal
    nodelay(stdscr, TRUE); // Make getch() non-blocking
    keypad(stdscr, TRUE);  // Enable special keys like arrow keys

    refresh();

    // Store the current time
    auto start_time = std::chrono::steady_clock::now();

    while (isRunning) {
        auto current_time = std::chrono::steady_clock::now();
        system("clear");
        input(getch());

        if (std::chrono::duration_cast<std::chrono::milliseconds>(current_time - start_time).count() > 200) {
            board.checkCollisionsAndMove();
            start_time = std::chrono::steady_clock::now();
        }


        board.render();

        // usleep(100000);
    }
}

void set_raw(bool set) {
    if (set) {
        system("stty raw");  // enable raw
    } else {
        system("stty -raw"); // disable raw
    }
}



void Game::start() {
    system("open -a Terminal PCC_semestral_project");
    set_raw(true);
    system("clear");
    std::cout << "\033[?25l"; // Hide cursor
    std::cout << "========== PRESS SPACE TO START THE GAME ==========" << "\r\n";
    char input = '\0';
    while (true) {
        if (input == ' ') {
            isRunning = true;
            run();
            break;
        }
        if (input == 'q') {
            stop();
            break;
        }
        read(STDIN_FILENO, &input, 1);
    }
}

void Game::stop() {
    isRunning = false;
    set_raw(false);
    endwin();
    std::cout << "\033[?25h";  // Show cursor
    system(R"(osascript -e 'tell application "Terminal" to close (every window whose name contains "PCC_semestral_project")')");
}


