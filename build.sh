#!/bin/bash

clang++ -ggdb -Wall -Wextra -std=c++23 sdl.cpp -I../include -lSDL3 -o out && ./out
