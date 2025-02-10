#include <pebble.h>

#include "MainMenu.h"

static Window *s_window;

static void main_menu_shopping_list_clicked(int index, void *ctx) {
    printf("Shopping list!\n");
}

static void prv_window_load(Window *window) {
  Layer *window_layer = window_get_root_layer(window);
  GRect bounds = layer_get_bounds(window_layer);

  SimpleMenuLayer* main_menu = main_menu_create(window, (MainMenuCallbacks_t){ main_menu_shopping_list_clicked }); 

  layer_add_child(window_layer, simple_menu_layer_get_layer(main_menu));
}


static void prv_window_unload(Window *window) {
    main_menu_destroy();
}

static void prv_init(void) {
  s_window = window_create();
  window_set_window_handlers(s_window, (WindowHandlers) {
    .load = prv_window_load,
    .unload = prv_window_unload,
  });
  const bool animated = true;
  window_stack_push(s_window, animated);
}

static void prv_deinit(void) {
  window_destroy(s_window);
}

int main(void) {
  prv_init();

  APP_LOG(APP_LOG_LEVEL_DEBUG, "Done initializing, pushed window: %p", s_window);

  app_event_loop();
  prv_deinit();
}
