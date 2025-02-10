#include <pebble.h>

static Window *s_window;
static SimpleMenuLayer *main_menu;

/* static struct SimpleMenuItem item1 = { */
/*         .title = "title", */
/*         .subtitle = NULL, */
/*         .icon = NULL, */
/*         .callback = NULL */
/* }; */
/*  */


static struct SimpleMenuItem item1;

static struct SimpleMenuItem* main_menu_items = {item1};
static const struct SimpleMenuSection main_menu_sections = {
    .title = NULL,
    .items = main_menu_items,
    .num_items = 1
};

static void prv_window_load(Window *window) {
  Layer *window_layer = window_get_root_layer(window);
  GRect bounds = layer_get_bounds(window_layer);

  main_menu = simple_menu_layer_create(
          GRect(0, 72, bounds.size.w, 20), window, &main_menu_sections, 1, NULL
  );

  layer_add_child(window_layer, simple_menu_layer_get_layer(main_menu));
}


static void prv_window_unload(Window *window) {
  simple_menu_layer_destroy(main_menu);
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
