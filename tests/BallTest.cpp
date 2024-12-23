#include "catch.hpp"
#include "../src/model/Ball.hpp"
#include <sstream>

TEST_CASE("Ball construction and basic properties", "[ball][basic]") {
    Ball ball(10, 20);
    
    SECTION("Constructor initializes position correctly") {
        REQUIRE(ball.getX() == 10);
        REQUIRE(ball.getY() == 20);
    }
    
    SECTION("Initial direction is within valid range") {
        Direction dir = ball.getDirection();
        REQUIRE(dir >= 0);
        REQUIRE(dir < 12);
    }
}

TEST_CASE("Ball movement in different directions", "[ball][movement]") {
    Ball ball(10, 10);
    
    SECTION("UP_LEFT movement") {
        ball.getDirection() = UP_LEFT;
        ball.move();
        REQUIRE(ball.getX() == 9);
        REQUIRE(ball.getY() == 9);
    }
    
    SECTION("STEEP_UP_RIGHT movement") {
        ball.getDirection() = STEEP_UP_RIGHT;
        ball.move();
        REQUIRE(ball.getX() == 11);
        REQUIRE(ball.getY() == 8);
    }
    
    SECTION("SHALLOW_DOWN_LEFT movement") {
        ball.getDirection() = SHALLOW_DOWN_LEFT;
        ball.move();
        REQUIRE(ball.getX() == 8);
        REQUIRE(ball.getY() == 11);
    }
}

TEST_CASE("Ball bouncing off walls", "[ball][bounce]") {
    Ball ball(10, 10);
    
    SECTION("Vertical wall bounces") {
        SECTION("UP_LEFT to DOWN_LEFT") {
            ball.getDirection() = UP_LEFT;
            ball.bounceOfWall();
            REQUIRE(ball.getDirection() == DOWN_LEFT);
        }
        
        SECTION("STEEP_DOWN_RIGHT to STEEP_UP_RIGHT") {
            ball.getDirection() = STEEP_DOWN_RIGHT;
            ball.bounceOfWall();
            REQUIRE(ball.getDirection() == STEEP_UP_RIGHT);
        }
    }
    
    SECTION("Platform bounces change direction appropriately") {
        SECTION("Left-moving to right-moving") {
            ball.getDirection() = UP_LEFT;
            ball.bounceOfPlatform();
            REQUIRE(ball.getDirection() >= 6);
        }
        
        SECTION("Right-moving to left-moving") {
            ball.getDirection() = UP_RIGHT;
            ball.bounceOfPlatform();
            REQUIRE(ball.getDirection() < 6);
        }
    }
}

TEST_CASE("Ball position reset", "[ball][reset]") {
    Ball ball(10, 20);
    
    SECTION("Reset returns to starting position") {
        ball.setX(50);
        ball.setY(60);
        ball.resetPosition();
        
        REQUIRE(ball.getX() == 10);
        REQUIRE(ball.getY() == 20);
    }
    
    SECTION("Reset randomizes direction within valid range") {
        ball.resetPosition();
        Direction dir = ball.getDirection();
        REQUIRE(dir >= 0);
        REQUIRE(dir < 12);
    }
}

TEST_CASE("Ball setters and getters", "[ball][accessors]") {
    Ball ball(10, 20);
    
    SECTION("Position setters and getters") {
        ball.setX(30);
        ball.setY(40);
        
        REQUIRE(ball.getX() == 30);
        REQUIRE(ball.getY() == 40);
    }
}

TEST_CASE("Ball stream output operator", "[ball][output]") {
    Ball ball(10, 20);
    
    SECTION("Output format is correct") {
        ball.getDirection() = UP_LEFT;
        std::stringstream ss;
        ss << ball;
        REQUIRE(ss.str() == "Ball x: 10, y: 20, direction: 0");
    }
}