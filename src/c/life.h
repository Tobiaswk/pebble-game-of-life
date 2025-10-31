#pragma once

#define RULE_SIZE 3

#include <stdio.h>
#include <stdint.h>
#include <pebble.h>

#define GOL_RULE_DEFAULT {3, 2, 3}
#define HEIGHT 144
#define WIDTH 168
#define TOTAL_BITS (HEIGHT * WIDTH)
#define ARRAY_SIZE ((TOTAL_BITS + 7) / 8)  // 3024 bytes

typedef struct {
    uint8_t data[ARRAY_SIZE];
} GOLGrid;

// Initialize (clear all bits to 0)
void gol_grid_init(GOLGrid *grid);

// Set bit at (row, col) to value (0 or 1)
void gol_grid_set(GOLGrid *grid, int row, int col, int value);

// Get bit at (row, col) - returns 0 or 1
int gol_grid_get(const GOLGrid *grid, int row, int col);


// More about game of life:
// https://en.wikipedia.org/wiki/Conway%27s_Game_of_Life

void gol_randomize_grid(GOLGrid *grid);

int grid_lives(int submatrix[3][3], const int rule[RULE_SIZE]);

void gol_clear_grid(GOLGrid *grid);

void gol_set_grid_cell(GOLGrid *grid, int row, int col, int value);

int gol_get_grid_cel(GOLGrid *grid, int row, int col);

void gol_copy_grid(GOLGrid *grid1, GOLGrid *grid2);

void gol_update_grid(GOLGrid *grid1, GOLGrid *grid2, const int rule[RULE_SIZE]);

void gol_update_grid_n_generations(int n, GOLGrid *grid1, GOLGrid *grid2,
                                   const int rule[RULE_SIZE]);

void gol_draw_grid(GOLGrid *grid, GContext *ctx);
