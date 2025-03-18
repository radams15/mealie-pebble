#include "MainMenu.h"

AutoMenuLayer_t* auto_menu_create(Window* window, AutoMenuItem_t* items, uint8_t count) {
    AutoMenuLayer_t* auto_menu = malloc(sizeof(AutoMenuLayer_t));

    Layer *window_layer = window_get_root_layer(window);
    GRect bounds = layer_get_bounds(window_layer);

    auto_menu->menu_sections = malloc(sizeof(SimpleMenuSection));
    auto_menu->menu_items = malloc(sizeof(SimpleMenuItem) * count);

    for(uint8_t i=0 ; i<count ; i++) {
        auto_menu->menu_items[i] = (SimpleMenuItem) {
            .title = items[i].title,
            .subtitle = items[i].subtitle,
            .callback = items[i].callback
        };
    }

    auto_menu->menu_sections[0] = (SimpleMenuSection) {
        .num_items = count,
        .items = auto_menu->menu_items
    };

    auto_menu->menu_layer = simple_menu_layer_create(
        bounds, window, auto_menu->menu_sections, 1, NULL
    );


    return auto_menu;
}

void auto_menu_destroy(AutoMenuLayer_t* layer) {
    simple_menu_layer_destroy(layer->menu_layer);
}
