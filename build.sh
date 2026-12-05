#!/bin/bash

set -e

gcc -Wall -Wextra main.c ./src/ppm-to-texture.c ./src/start-screen.c ./src/load-menu.c ./src/mouse-click-logic.c ./src/create-new-game.c ./src/layout.c ./src/settings-menu.c ./src/game-window.c  -o bin/main -lSDL3 -lSDL3_ttf -lm
