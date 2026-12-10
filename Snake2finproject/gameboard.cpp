#include "gameboard.h"
#include "constants.h"
#include "raylib.h"

void GameBoard::draw() {
	for (int i = 0; i < Constants::GRID_ROWS; ++i) {
		for (int j = 0; j < Constants::GRID_COLS; ++j) {
			DrawRectangle(j*Constants::CELL_SIZE, i*Constants::CELL_SIZE,
				Constants::CELL_SIZE, Constants::CELL_SIZE, ((i+j)%2==0?Constants::COLOR_BG_TILE_DARK: Constants::COLOR_BG_TILE_LIGHT));
		}
	}
}