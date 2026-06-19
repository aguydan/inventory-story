#!/bin/bash

clang++ -ggdb -Wall -Wextra -std=c++23 sdl.cpp font.cpp sdl-wrapper.cpp -I/usr/include/freetype2 -lSDL3 -lfreetype -o out && ./out
