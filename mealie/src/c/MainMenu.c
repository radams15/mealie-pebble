#include "MainMenu.h"

static SimpleMenuLayer *menu;

static SimpleMenuItem menu_items[1];
static SimpleMenuSection menu_sections[1];

static void init_sections() {
  menu_sections[0] = (SimpleMenuSection) {
    .num_items = 1,
    .items = menu_items
  };
}

static void init_items(MainMenuCallbacks_t* callbacks) {
  menu_items[0] = (SimpleMenuItem) {
    .title = "Shopping Lists",
    .callback = callbacks->shopping_list_cb
  };
}


SimpleMenuLayer* main_menu_create(Window* window, MainMenuCallbacks_t callbacks) {
  Layer *window_layer = window_get_root_layer(window);
  GRect bounds = layer_get_bounds(window_layer);

  init_sections();
  init_items(&callbacks);

  menu = simple_menu_layer_create(
          bounds, window, &menu_sections, 1, NULL
  );


  return menu;
}

void main_menu_destroy() {
  simple_menu_layer_destroy(menu);
}
