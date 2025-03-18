#include "MainMenu.h"

AutoMenuLayer_t* main_menu;

AutoMenuItem_t main_menu_items[] = {
  {
      .title = "Title 1",
      .subtitle = "Title 2",
      .callback = NULL
  }
};

AutoMenuLayer_t* main_menu_create(Window* window, MainMenuCallbacks_t callbacks) {
  Layer *window_layer = window_get_root_layer(window);
  GRect bounds = layer_get_bounds(window_layer);

  main_menu = auto_menu_create(window, &main_menu_items, 1);

  return main_menu;
}

void main_menu_destroy() {
  auto_menu_destroy(main_menu);
}
