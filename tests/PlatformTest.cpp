#include "catch.hpp"
#include "../src/model/Platform.hpp"

TEST_CASE("Platform construction and initialization", "[platform][basic]") {
    Platform platform(10, 20, 5);
    
    SECTION("Constructor properly initializes all values") {
        REQUIRE(platform.getX() == 10);
        REQUIRE(platform.getY() == 20);
        REQUIRE(platform.getPlatformSize() == 5);
        REQUIRE(platform.getScore() == 0);
    }
}

TEST_CASE("Platform vertical movement", "[platform][movement]") {
    Platform platform(10, 20, 5);
    
    SECTION("Moving up decreases Y coordinate when not at top") {
        platform.setY(10);
        platform.moveUp();
        REQUIRE(platform.getY() == 9);
    }
    
    SECTION("Moving up stops at boundary (y = 0)") {
        platform.setY(0);
        platform.moveUp();
        REQUIRE(platform.getY() == 0);
    }
    
    SECTION("Moving down increases Y coordinate when not at bottom") {
        platform.setY(20);
        platform.moveDown();
        REQUIRE(platform.getY() == 21);
    }
    
    SECTION("Moving down stops at boundary (y = 2 * startingY)") {
        platform.setY(40); // 2 * startingY
        platform.moveDown();
        REQUIRE(platform.getY() == 40);
    }
}

TEST_CASE("Platform position reset", "[platform][reset]") {
    Platform platform(10, 20, 5);
    
    SECTION("Reset position returns to starting coordinates") {
        platform.setX(30);
        platform.setY(40);
        platform.resetPosition();
        
        REQUIRE(platform.getX() == 10);
        REQUIRE(platform.getY() == 20);
    }
}

TEST_CASE("Platform score management", "[platform][score]") {
    Platform platform(10, 20, 5);
    
    SECTION("Score starts at zero") {
        REQUIRE(platform.getScore() == 0);
    }
    
    SECTION("Score increases correctly") {
        platform.increaseScore();
        REQUIRE(platform.getScore() == 1);
        
        platform.increaseScore();
        platform.increaseScore();
        REQUIRE(platform.getScore() == 3);
    }
    
    SECTION("Score reset works") {
        platform.increaseScore();
        platform.increaseScore();
        platform.resetScore();
        REQUIRE(platform.getScore() == 0);
    }
}

TEST_CASE("Platform setters and getters", "[platform][accessors]") {
    Platform platform(10, 20, 5);
    
    SECTION("X coordinate setter and getter") {
        platform.setX(15);
        REQUIRE(platform.getX() == 15);
    }
    
    SECTION("Y coordinate setter and getter") {
        platform.setY(25);
        REQUIRE(platform.getY() == 25);
    }
    
    SECTION("Platform size getter") {
        REQUIRE(platform.getPlatformSize() == 5);
    }
}

TEST_CASE("Platform movement sequence", "[platform][movement][sequence]") {
    Platform platform(10, 20, 5);
    
    SECTION("Complex movement sequence") {
        // Move up several times
        platform.moveUp();
        platform.moveUp();
        REQUIRE(platform.getY() == 18);
        
        // Move down back to original position
        platform.moveDown();
        platform.moveDown();
        REQUIRE(platform.getY() == 20);
        
        // Try moving past boundaries
        for(size_t i = 0; i < 25; ++i) {
            platform.moveUp();
        }
        REQUIRE(platform.getY() == 0);
        
        for(size_t i = 0; i < 50; ++i) {
            platform.moveDown();
        }
        REQUIRE(platform.getY() == 40); // 2 * startingY
    }
}