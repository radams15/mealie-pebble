#include "MainMenu.h"

AutoMenuLayer_t* main_menu;


void shopping_list_window_load(Window* window);

AutoMenuItem_t main_menu_items[] = {
  {
      .title = "Shopping List",
      .subtitle = NULL,
      .callback = NULL
  }
};

static void main_window_load(Window *window) {
  Layer *window_layer = window_get_root_layer(window);
  GRect bounds = layer_get_bounds(window_layer);

  AutoMenuLayer_t* main_menu = main_menu_create(window); 

  layer_add_child(window_layer, simple_menu_layer_get_layer(main_menu->menu_layer));
}

void shopping_list_window_init(Window* window) {
  main_menu_window = window_create();

  window_set_window_handlers(main_menu_window, (WindowHandlers) {
    .load = main_window_load,
    .unload = main_window_unload,
  });

  window_stack_push(main_menu_window, true);
}

AutoMenuLayer_t* main_menu_create(Window* window) {
  Layer *window_layer = window_get_root_layer(window);
  GRect bounds = layer_get_bounds(window_layer);

  main_menu = auto_menu_create(window, &main_menu_items, 1);

  return main_menu;
}

void main_menu_destroy() {
  auto_menu_destroy(main_menu);
}
