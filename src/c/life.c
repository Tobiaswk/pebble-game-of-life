#include "life.h"
#include <pebble.h>

// Initialize (clear all bits)
void gol_grid_init(GOLGrid *grid) {
    memset(grid->data, 0, ARRAY_SIZE);
}

// Set bit at (row, col) to value (0 or 1)
void gol_grid_set(GOLGrid *grid, int row, int col, int value) {
    int idx = row * WIDTH + col;
    int byte_idx = idx >> 3;      // idx / 8
    int bit_idx = idx & 7;         // idx % 8
    
    if (value) {
        grid->data[byte_idx] |= (1 << bit_idx);
    } else {
        grid->data[byte_idx] &= ~(1 << bit_idx);
    }
}

// Get bit at (row, col)
int gol_grid_get(const GOLGrid *grid, int row, int col) {
    int idx = row * WIDTH + col;
    int byte_idx = idx >> 3;
    int bit_idx = idx & 7;
    
    return (grid->data[byte_idx] >> bit_idx) & 1;
}

int gol_cell_lives(int submatrix[3][3], const int rule[RULE_SIZE])
{
	int cell = submatrix[1][1];
	int live_cells = 0;

	for (int row = 0; row < 3; row++)
	{
		for (int col = 0; col < 3; col++)
		{
			if (col == 1 && row == 1)
				continue;

			live_cells += submatrix[row][col];
		}
	}

	return (cell == 1 && (live_cells >= rule[1] && live_cells <= rule[0])) ||
		   (cell == 0 && live_cells == rule[2]);
}


void gol_randomize_grid(GOLGrid *grid) {
  for (int row = 1; row < HEIGHT; row++) {
    for (int col = 1; col < WIDTH; col++) {
      gol_set_grid_cell(grid, row, col, rand() % 2);
    }
  }
}

void gol_clear_grid(GOLGrid *grid) {
  gol_grid_init(grid);
}

void gol_set_grid_cell(GOLGrid *grid, int row, int col, int value) {
  gol_grid_set(grid, row, col, value);
}

int gol_get_grid_cel(GOLGrid *grid, int row, int col) {
  return gol_grid_get(grid, row, col);
}

void gol_copy_grid(GOLGrid *grid1, 
                GOLGrid *grid2) {
  for (int row = 1; row < HEIGHT + 1; row++) {
    for (int col = 1; col < WIDTH + 1; col++) {
      gol_grid_set(grid2, row, col, gol_grid_get(grid1, row, col));
    memcpy(grid2->data, grid1->data, ARRAY_SIZE);
}
    }
  }
}

void gol_update_grid(GOLGrid *grid1, 
                  GOLGrid *grid2, const int rule[RULE_SIZE]) {
  for (int row = 1; row < HEIGHT; row++) {
    for (int col = 1; col < WIDTH; col++) {
      int pre_row = row - 1;
      if (pre_row == 0)
        pre_row = HEIGHT;

      int pos_row = row + 1;
      if (pos_row == HEIGHT + 1)
        pos_row = 1;

      int pre_col = col - 1;
      if (pre_col == 0)
        pre_col = WIDTH;

      int pos_col = col + 1;
      if (pos_col == WIDTH + 1)
        pos_col = 1;

      int submatrix[3][3];
      submatrix[0][0] = gol_get_grid_cel(grid1, pre_row, pre_col);
      submatrix[0][1] = gol_get_grid_cel(grid1, pre_row, col);
      submatrix[0][2] = gol_get_grid_cel(grid1, pre_row, pos_col);
      submatrix[1][0] = gol_get_grid_cel(grid1, row, pre_col);
      submatrix[1][1] = gol_get_grid_cel(grid1, row, col);
      submatrix[1][2] = gol_get_grid_cel(grid1, row, pos_col);
      submatrix[2][0] = gol_get_grid_cel(grid1, pos_row, pre_col);
      submatrix[2][1] = gol_get_grid_cel(grid1, pos_row, col);
      submatrix[2][2] = gol_get_grid_cel(grid1, pos_row, pos_col);

      gol_set_grid_cell(grid2, row, col, gol_cell_lives(submatrix, rule));
    }
  }

  gol_copy_grid(grid2, grid1);
}

void gol_update_grid_n_generations(int n, GOLGrid *grid1, GOLGrid *grid2,
                                   const int rule[RULE_SIZE]) {
  if (n <= 0)
    return;

  for (int i = 0; i <= n; i++) {
    gol_update_grid(grid1, grid2, rule);
  }
}

void gol_draw_grid(GOLGrid *grid, GContext *ctx) {
  for (int row = 0; row < HEIGHT; row++) {
    for (int col = 0; col < WIDTH; col++) {
      graphics_context_set_stroke_color(ctx, GColorBlack);
      graphics_draw_pixel(ctx, GPoint(row, col ));

      // We never draw cells over time area for readabilty
      if ((((col >= 0 && col <= 74) || col > 100) ||
            ((row >= 0 && row <= 12) || row > 131))) {
        // We only draw if ther is a cell
        if (gol_grid_get(grid, row, col)) {
          graphics_context_set_stroke_color(ctx, GColorWhite);
          graphics_draw_pixel(ctx, GPoint(row, col));
        }
      }

    }
  }

}
