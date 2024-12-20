//
//
// #include <iostream>
// #include <ostream>
// #include "model/Ball.hpp"
//
//
//
// int main() {
//     Ball ball;
//     std::cout << ball << std::endl;
//     ball.move();
//     std::cout << ball << std::endl;
//     return 0;
// }

#include <stdio.h>
#include <unistd.h>
#include <termios.h>
#include <ctype.h>
#include <iostream>
#include <condition_variable>

#include "Game.hpp"

static struct termios old_settings, new_settings;

void set_raw(bool set) {
    if (set) {
        system("stty raw");  // enable raw
    } else {
        system("stty -raw"); // disable raw
    }
}

int main() {

    // Game game;
    // game.start();
    //
    // set_raw(true);
    //
    //
    // system("clear");
    //
    // char input = '\0';
    // do {
    //     // printf("\033[2J\033[H");      // Clear screen and move cursor to top
    //     if (iscntrl(input)) {
    //         printf("%i\n", (int)input);
    //     } else {
    //         printf("%i ('%c')\n", (int)input, input);
    //     }
    //     read(STDIN_FILENO, &input, 1);
    // } while (input != 0x71);    // Exit on 'q' (0x71)
    //
    // set_raw(false);
    //
    // std::cout << "hey I am here too";
    // std::cout.flush();

    // THIS IS THE COMMAND FOR CLOSING THE WINDOW
    // system("osascript -e 'tell application \"Terminal\" to close (every window whose name contains \"PCC_semestral_project\")'");

// --------------------------------------------------------------------------------------------------------------------------------------------


    // printf("\033[?1049h"); // Switch to the alternate screen buffer
    // tcgetattr(STDIN_FILENO, &old_settings);
    // new_settings = old_settings;
    // cfmakeraw(&new_settings);
    // new_settings.c_oflag |= OPOST;    // Enable post-processing
    // new_settings.c_cc[VMIN] = 0;      // No minimum characters
    // new_settings.c_cc[VTIME] = 1;     // Timeout of 0.1 seconds
    // tcsetattr(STDIN_FILENO, TCSANOW, &new_settings);
    //
    // char input = '\0';
    // do {
    //     printf("\033[2J\033[H");      // Clear screen and move cursor to top
    //     if (iscntrl(input)) {
    //         printf("%i\n", (int)input);
    //     } else {
    //         printf("%i ('%c')\n", (int)input, input);
    //     }
    //     read(STDIN_FILENO, &input, 1);
    // } while (input != 0x71);    // Exit on 'q' (0x71)
    //
    // tcsetattr(STDIN_FILENO, TCSANOW, &old_settings);
    // printf("\033[?1049l");            // Switch back to the normal screen buffer
    //
    // set_raw(false);

    // --------------------------------------------------------------------------------------------------------------------------------------------

    Board board(4, 100);
    board.render();

    return 0;
}


