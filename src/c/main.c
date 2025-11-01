#include "life.h"
#include "pebble_extensions.h"
#include <pebble.h>

static uint32_t PERSIST_KEY = 0;

static time_t last_update = 0;

static GFont s_font;
static Window *s_window;
static TextLayer *s_text_layer;
static Layer *s_gol_layer;
static int s_current_frame = 0;

static int s_gol_generation = 0;
static int s_gol_rule[] = GOL_RULE_DEFAULT;
static GOLGrid s_gol_grid;
static GOLGrid s_gol_grid_aux;

static void prv_persist_state(void) {
  persist_write_data_chunked(PERSIST_KEY, &s_gol_grid, sizeof(GOLGrid));
}

static void prv_load_state(void) {
  if (persist_exists(PERSIST_KEY))
    persist_read_data_chunked(PERSIST_KEY, &s_gol_grid, sizeof(GOLGrid));
  else
    gol_randomize_grid(&s_gol_grid);
}

static void prv_select_click_handler(ClickRecognizerRef recognizer,
                                     void *context) {
  text_layer_set_text(s_text_layer, "Select");
}

static void prv_up_click_handler(ClickRecognizerRef recognizer, void *context) {
  text_layer_set_text(s_text_layer, "Up");
}

static void prv_down_click_handler(ClickRecognizerRef recognizer,
                                   void *context) {
  text_layer_set_text(s_text_layer, "Down");
}

static void prv_click_config_provider(void *context) {
  window_single_click_subscribe(BUTTON_ID_SELECT, prv_select_click_handler);
  window_single_click_subscribe(BUTTON_ID_UP, prv_up_click_handler);
  window_single_click_subscribe(BUTTON_ID_DOWN, prv_down_click_handler);
}

static void prv_tick_handler(struct tm *tick_time, TimeUnits units_changed) {
  time_t current_time = time(NULL);

  if (current_time - last_update >= 1) {
    layer_mark_dirty(s_gol_layer);
    last_update = current_time;
  }

  /* prv_update_time(); */
  /* prv_update_pet_state(); */
  /* prv_update_display(); */
}

static void s_gol_update_proc(Layer *layer, GContext *ctx) {
  GRect bounds = layer_get_bounds(layer);

  time_t now = time(NULL);
  struct tm *tick_time = localtime(&now);

  // Clear entire screen to black in one operation
  graphics_context_set_fill_color(ctx, GColorBlack);
  graphics_fill_rect(ctx, layer_get_bounds(s_gol_layer), 0, GCornerNone);

  gol_draw_grid(&s_gol_grid, ctx);
  gol_update_grid(&s_gol_grid, &s_gol_grid_aux, s_gol_rule);
  /* gol_update_grid_n_generations(1, &s_gol_grid, &s_gol_grid_aux, s_gol_rule);
   */
  /* gol_generation++; */

  static char time_buffer[16];
  /* strftime(time_buffer, sizeof(time_buffer), */
  /*          clock_is_24h_style() ? "%H:%M" : "%I:%M %p", tick_time); */
  strftime(time_buffer, sizeof(time_buffer), "%H:%M", tick_time);
  text_layer_set_text(s_text_layer, time_buffer);
}

static void prv_window_load(Window *window) {
  Layer *window_layer = window_get_root_layer(window);
  GRect bounds = layer_get_bounds(window_layer);

  s_gol_layer = layer_create(bounds);
  layer_set_update_proc(s_gol_layer, s_gol_update_proc);
  layer_add_child(window_layer, s_gol_layer);

  s_font =
      fonts_load_custom_font(resource_get_handle(RESOURCE_ID_BLOCK_FONT_23));
  /* s_text_layer = text_layer_create(GRect(44, 50, 80, 10)); */
  s_text_layer = text_layer_create(GRect(0, 72, bounds.size.w, 30));
  text_layer_set_background_color(s_text_layer, GColorClear);
  /* text_layer_set_background_color(s_text_layer, GColorBlack); */
  text_layer_set_text_color(s_text_layer, GColorWhite);
  text_layer_set_text_alignment(s_text_layer, GTextAlignmentCenter);
  text_layer_set_font(s_text_layer, s_font);
  layer_add_child(window_layer, text_layer_get_layer(s_text_layer));
}

static void prv_window_unload(Window *window) {
  text_layer_destroy(s_text_layer);
  fonts_unload_custom_font(s_font);
}

static void prv_init(void) {
  gol_grid_init(&s_gol_grid);
  gol_grid_init(&s_gol_grid_aux);

  prv_load_state();

  s_window = window_create();
  window_set_click_config_provider(s_window, prv_click_config_provider);
  window_set_window_handlers(s_window, (WindowHandlers){
                                           .load = prv_window_load,
                                           .unload = prv_window_unload,
                                       });

  tick_timer_service_subscribe(SECOND_UNIT, prv_tick_handler);
  window_stack_push(s_window, true);
}

static void prv_deinit(void) {
  prv_persist_state();

  window_destroy(s_window);
}

static void timer_callback(void *data) {
  s_current_frame = (s_current_frame + 1) % 4 /* NUM_FRAMES */;
  layer_mark_dirty(s_gol_layer);

  // Schedule next frame
  app_timer_register(100, timer_callback, NULL);
}

int main(void) {
  prv_init();

  APP_LOG(APP_LOG_LEVEL_DEBUG, "Done initializing, pushed window: %p",
          s_window);

  app_event_loop();
  prv_deinit();
}
