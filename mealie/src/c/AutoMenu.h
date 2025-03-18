#ifndef AUTOMENU_H
#define AUTOMENU_H

#include <pebble.h>

typedef void (*menu_select_callback)(int, void*);

typedef struct AutoMenuItem {
    char title[32];
    char subtitle[32];
    menu_select_callback callback;
} AutoMenuItem_t;

typedef struct AutoMenuLayer {
    SimpleMenuLayer* menu_layer;

    SimpleMenuItem* menu_items;
    SimpleMenuSection* menu_sections;

    uint8_t num_items;
    uint8_t num_sections;
} AutoMenuLayer_t;

AutoMenuLayer_t* auto_menu_create(Window* window, AutoMenuItem_t* items, uint8_t count);

void auto_menu_destroy(AutoMenuLayer_t* layer);


#endif
