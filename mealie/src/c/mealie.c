#include <pebble.h>

#include "MainMenu.h"

static Window* main_menu_window;

static void main_menu_shopping_list_clicked(int index, void *ctx) {
    printf("Shopping list!\n");
}

static void main_window_load(Window *window) {
  Layer *window_layer = window_get_root_layer(window);
  GRect bounds = layer_get_bounds(window_layer);

  AutoMenuLayer_t* main_menu = main_menu_create(window, (MainMenuCallbacks_t){ main_menu_shopping_list_clicked }); 

  layer_add_child(window_layer, simple_menu_layer_get_layer(main_menu->menu_layer));
}

static void main_window_unload(Window *window) {
    main_menu_destroy();
}

static void main_window_init(void) {
  main_menu_window = window_create();

  window_set_window_handlers(main_menu_window, (WindowHandlers) {
    .load = main_window_load,
    .unload = main_window_unload,
  });

  window_stack_push(main_menu_window, true);
}

static void prv_deinit(void) {
  window_destroy(main_menu_window);
}

int main(void) {
  main_window_init();

  APP_LOG(APP_LOG_LEVEL_DEBUG, "Done initializing, pushed window: %p", main_menu_window);

  app_event_loop();
  prv_deinit();
}
