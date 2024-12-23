# C++ PONG GAME
This project created as a semestral work of subject B6B36CPP by Tomáš Holý

The topic of my work is a remake of a two-player game called PONG, where each player 
controls his paddle and tries to not let the ball reach his side of the map.

## Build

 - Navigate to the root folder

```cpp
mkdir build
cd build
cmake ..
make
./PCC_semestral_project
```
 - Alternatively to view help:

```cpp
...
make
./PCC_semestral_project --help
```

 - To run tests:

```cpp
...
make
./unit_tests
```

## Controls

When the game starts, it asks you to press space for the game to start.

- q - quit the game  
- r - reset the game  
- w - move player on the left up  
- s - move player on the left down  
- o - move player on the right up  
- l - move player on the right down

## Features

When the ball hits the paddle, the ball may change the direction.

## Testing

Key methods are covered by simple unit tests.

