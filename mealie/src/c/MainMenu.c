#include <pebble.h>

static SimpleMenuLayer *main_menu;
static SimpleMenuItem item1;

static SimpleMenuItem main_menu_items[1];
static const SimpleMenuSection main_menu_sections[1];

SimpleMenuLayer* main_menu_create(Window* window) {
  Layer *window_layer = window_get_root_layer(window);
  GRect bounds = layer_get_bounds(window_layer);

  main_menu = simple_menu_layer_create(
          bounds, window, &main_menu_sections, 1, NULL
  );

  return main_menu;
}

void main_menu_destroy() {
  simple_menu_layer_destroy(main_menu);
}
