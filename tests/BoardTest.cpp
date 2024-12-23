#include "catch.hpp"
#include "../src/model/Board.hpp"

TEST_CASE("Board initialization", "[board]") {
    SECTION("Basic board creation") {
        Board board(20, 10);
        auto [leftPlayer, rightPlayer] = board.getPlayers();
        Ball& ball = board.getBall();
        
        // Check initial ball position
        CHECK(ball.getX() == 10);  // width/2
        CHECK(ball.getY() == 5);   // height/2
        
        // Check players initial positions
        CHECK(leftPlayer.getX() == 1);
        CHECK(leftPlayer.getY() == 3);  // height/2 - (PLATFORM_SIZE-1)/2
        CHECK(rightPlayer.getX() == 19); // width-1
        CHECK(rightPlayer.getY() == 3);  // height/2 - (PLATFORM_SIZE-1)/2
    }
}

TEST_CASE("Ball collision detection", "[board]") {
    Board board(20, 10);
    
    SECTION("Ball collides with left platform") {
        auto& ball = board.getBall();
        ball.setX(2);  // Position right before left platform
        
        // Position ball to hit platform
        auto [leftPlayer, rightPlayer] = board.getPlayers();
        ball.setY(leftPlayer.getY());
        
        CHECK(board.isTherePlatform('l') == true);
        ball.setDirection(DOWN_LEFT);
        board.checkCollisionsAndMove();
        // Ball should bounce off and move right
        CHECK(ball.getX() > 2);
    }
    
    SECTION("Ball collides with right platform") {
        auto& ball = board.getBall();
        ball.setX(18);  // Position right before right platform

        // Position ball to hit platform
        auto [leftPlayer, rightPlayer] = board.getPlayers();
        ball.setY(rightPlayer.getY());
        ball.setDirection(SHALLOW_UP_RIGHT);
        CHECK(board.isTherePlatform('r') == true);

        board.checkCollisionsAndMove();
        // Ball should bounce off and move left
        CHECK(ball.getX() < 18);
    }
}

TEST_CASE("Scoring system", "[board]") {
    Board board(20, 10);
    auto [leftPlayer, rightPlayer] = board.getPlayers();
    
    SECTION("Right player scores") {
        auto& ball = board.getBall();
        ball.setX(0);  // Ball at leftmost position
        ball.setY(0);  // Away from platform

        CHECK(board.isTherePlatform('l') == false);
        board.checkCollisionsAndMove();
        CHECK(rightPlayer.getScore() == 1);
    }
    
    SECTION("Left player scores") {
        auto& ball = board.getBall();
        ball.setX(19);  // Ball at rightmost position
        ball.setY(0);   // Away from platform

        board.checkCollisionsAndMove();
        CHECK(leftPlayer.getScore() == 1);
    }
}

TEST_CASE("Board reset", "[board]") {
    Board board(20, 10);
    auto& ball = board.getBall();
    auto [leftPlayer, rightPlayer] = board.getPlayers();
    
    // Move everything out of initial position
    ball.setX(5);
    ball.setY(7);
    leftPlayer.setY(8);
    rightPlayer.setY(2);
    
    board.resetBoard();
    
    CHECK(ball.getX() == 10);  // width/2
    CHECK(ball.getY() == 5);   // height/2
    CHECK(leftPlayer.getY() == 3);  // Initial position
    CHECK(rightPlayer.getY() == 3); // Initial position
}

TEST_CASE("Wall collisions", "[board]") {
    Board board(20, 10);
    auto& ball = board.getBall();

    SECTION("Top wall collision") {
        ball.setY(0);
        ball.setDirection(UP_LEFT);
        board.checkCollisionsAndMove();
        CHECK(ball.getY() > 0);
    }
    
    SECTION("Bottom wall collision") {
        ball.setY(10);  // height
        ball.setDirection(DOWN_LEFT);
        board.checkCollisionsAndMove();
        CHECK(ball.getY() < 10);
    }
}