#include "life.h"
#include <pebble.h>

// Initialize (clear all bits)
void gol_grid_init(GOLGrid *grid) { memset(grid->data, 0, ARRAY_SIZE); }

// Set bit at (row, col) to value (0 or 1)
void gol_grid_set(GOLGrid *grid, int row, int col, int value) {
  int idx = row * WIDTH + col;
  int byte_idx = idx >> 3; // idx / 8
  int bit_idx = idx & 7;   // idx % 8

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

int gol_cell_lives(int submatrix[3][3], const int rule[RULE_SIZE]) {
  int cell = submatrix[1][1];
  int live_cells = 0;

  for (int row = 0; row < 3; row++) {
    for (int col = 0; col < 3; col++) {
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
      gol_grid_set(grid, row, col, rand() % 2);
    }
  }
/* gol_grid_set(grid, 74, 50, 1); */
/* gol_grid_set(grid, 72, 51, 1); */
/* gol_grid_set(grid, 74, 51, 1); */
/* gol_grid_set(grid, 62, 52, 1); */
/* gol_grid_set(grid, 63, 52, 1); */
/* gol_grid_set(grid, 70, 52, 1); */
/* gol_grid_set(grid, 71, 52, 1); */
/* gol_grid_set(grid, 84, 52, 1); */
/* gol_grid_set(grid, 85, 52, 1); */
/* gol_grid_set(grid, 61, 53, 1); */
/* gol_grid_set(grid, 65, 53, 1); */
/* gol_grid_set(grid, 70, 53, 1); */
/* gol_grid_set(grid, 71, 53, 1); */
/* gol_grid_set(grid, 84, 53, 1); */
/* gol_grid_set(grid, 85, 53, 1); */
/* gol_grid_set(grid, 50, 54, 1); */
/* gol_grid_set(grid, 51, 54, 1); */
/* gol_grid_set(grid, 60, 54, 1); */
/* gol_grid_set(grid, 66, 54, 1); */
/* gol_grid_set(grid, 70, 54, 1); */
/* gol_grid_set(grid, 71, 54, 1); */
/* gol_grid_set(grid, 50, 55, 1); */
/* gol_grid_set(grid, 51, 55, 1); */
/* gol_grid_set(grid, 60, 55, 1); */
/* gol_grid_set(grid, 64, 55, 1); */
/* gol_grid_set(grid, 66, 55, 1); */
/* gol_grid_set(grid, 67, 55, 1); */
/* gol_grid_set(grid, 72, 55, 1); */
/* gol_grid_set(grid, 74, 55, 1); */
/* gol_grid_set(grid, 60, 56, 1); */
/* gol_grid_set(grid, 66, 56, 1); */
/* gol_grid_set(grid, 74, 56, 1); */
/* gol_grid_set(grid, 61, 57, 1); */
/* gol_grid_set(grid, 65, 57, 1); */
/* gol_grid_set(grid, 62, 58, 1); */
/* gol_grid_set(grid, 63, 58, 1); */
}

void gol_clear_grid(GOLGrid *grid) { gol_grid_init(grid); }

void gol_copy_grid(GOLGrid *grid1, GOLGrid *grid2) {
  memcpy(grid2->data, grid1->data, ARRAY_SIZE);
}

void gol_update_grid(GOLGrid *grid1, GOLGrid *grid2,
                     const int rule[RULE_SIZE]) {
  int min_row = HEIGHT, max_row = 0;
  int min_col = WIDTH, max_col = 0;
  bool changed = false;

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
      submatrix[0][0] = gol_grid_get(grid1, pre_row, pre_col);
      submatrix[0][1] = gol_grid_get(grid1, pre_row, col);
      submatrix[0][2] = gol_grid_get(grid1, pre_row, pos_col);
      submatrix[1][0] = gol_grid_get(grid1, row, pre_col);
      submatrix[1][1] = gol_grid_get(grid1, row, col);
      submatrix[1][2] = gol_grid_get(grid1, row, pos_col);
      submatrix[2][0] = gol_grid_get(grid1, pos_row, pre_col);
      submatrix[2][1] = gol_grid_get(grid1, pos_row, col);
      submatrix[2][2] = gol_grid_get(grid1, pos_row, pos_col);

      int old_val = gol_grid_get(grid1, row, col);
      int new_val = gol_cell_lives(submatrix, rule);

      gol_grid_set(grid2, row, col, new_val);

      if (old_val != new_val) {
        changed = true;
        if (row < min_row)
          min_row = row;
        if (row > max_row)
          max_row = row;
        if (col < min_col)
          min_col = col;
        if (col > max_col)
          max_col = col;
      }
    }
  }

  gol_copy_grid(grid2, grid1);

  if (changed) {
    grid1->dirty.x = min_col;
    grid1->dirty.y = min_row;
    grid1->dirty.width = max_col - min_col + 1;
    grid1->dirty.height = max_row - min_row + 1;
    grid1->dirty.is_dirty = true;
  } else {
    grid1->dirty.is_dirty = false;
  }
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
  int draw = 0;
  if (!grid->dirty.is_dirty)
    return;

  GRect dirty = GRect(grid->dirty.x, grid->dirty.y, grid->dirty.width,
                      grid->dirty.height);

  for (int row = dirty.origin.y; row < dirty.origin.y + dirty.size.h; row++) {

    for (int col = dirty.origin.x; col < dirty.origin.x + dirty.size.w; col++) {
      // We never draw cells over time area for readabilty
      if ((((col >= 0 && col <= 74) || col > 100) ||
           ((row >= 0 && row <= 12) || row > 131))) {
        // We only draw if there is a cell
        if (gol_grid_get(grid, row, col)) {
          graphics_context_set_stroke_color(ctx, GColorWhite);
          graphics_draw_pixel(ctx, GPoint(row, col));
          draw++;
        }
      }
    }
  }

  APP_LOG(APP_LOG_LEVEL_DEBUG, "draws: %d", draw);
  grid->dirty.is_dirty = false;
}
