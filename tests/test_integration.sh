#!/bin/bash
set -e

# Compile the game
g++ -std=c++17 -Wall -Wextra -pedantic \
main.cpp maze.cpp entity.cpp enemy.cpp game_history.cpp \
-o maze_game

# Test hints, movement, undo, invalid moves, and quit
output=$(printf 'H\nR\nZ\nU\nQ\n' | ./maze_game)

echo "$output" | grep -q "Hint: RIGHT"
echo "$output" | grep -q "Last turn undone."
echo "$output" | grep -q "That move hits a wall"
echo "$output" | grep -q "Thanks for playing!"

echo "All integration smoke tests passed!"
