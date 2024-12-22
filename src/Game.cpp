//
// Created by Tom Holý on 19.12.2024.
//

#include "Game.hpp"
#include <iostream>
#include <unistd.h>
#include <termios.h>
#include <condition_variable>
#include <ncurses.h>
#include <chrono>

constexpr size_t BOARD_WIDTH = 70;
constexpr size_t BOARD_HEIGHT = 16;

/// \brief Constructs a Game object and initializes the board and running state.
Game::Game(): board(BOARD_WIDTH, BOARD_HEIGHT), isRunning(false) {
}

/// \brief Default destructor for the Game class.
Game::~Game() = default;

/// \brief Gets the board object.
/// \return Reference to the board object.
Board& Game::getBoard() {
    return board;
}

/// \brief Processes user input to control the game.
/// \param input Character input from the user.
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
        board.getPlayers().second.resetScore();
        board.getPlayers().first.resetScore();
    }
    if (input == 'q') {
        stop();
    }
}

/// \brief Runs the game loop, handling input and updating the game state.
void Game::run() {
    initscr();    // Initialize ncurses mode
    cbreak();     // Disable line buffering
    noecho();     // Don't echo keypresses to the terminal
    nodelay(stdscr, TRUE); // Make getch() non-blocking
    keypad(stdscr, TRUE);  // Enable special keys like arrow keys

    refresh();

    // Store the current time
    auto start_time = std::chrono::steady_clock::now();

    // MAIN GAME LOOP
    while (isRunning) {
        auto current_time = std::chrono::steady_clock::now();
        system("clear");
        input(getch());

        if (std::chrono::duration_cast<std::chrono::milliseconds>(current_time - start_time).count() > 100) {
            board.checkCollisionsAndMove();
            start_time = std::chrono::steady_clock::now();
        }

        board.render();
    }
}

/// \brief Sets the terminal to raw mode or disables it.
/// \param set Boolean indicating whether to enable or disable raw mode.
void set_raw(bool set) {
    if (set) {
        system("stty raw");  // enable raw
    } else {
        system("stty -raw"); // disable raw
    }
}

/// \brief Starts the game, waiting for user input to begin the game loop.
void Game::start() {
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

/// \brief Stops the game, resetting terminal settings and exiting the program.
void Game::stop() {
    isRunning = false;
    set_raw(false);
    nocbreak();
    echo();
    endwin();
    std::cout << "\033[?25h";  // Show cursor
    system("stty sane");
    std::exit(EXIT_SUCCESS);
}