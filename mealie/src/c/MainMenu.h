#ifndef MAINMENU_H
#define MAINMENU_H

#include <pebble.h>

typedef void (*menu_select_callback)(int, void*);

typedef struct MainMenuCallbacks {
    menu_select_callback shopping_list_cb;
} MainMenuCallbacks_t;

SimpleMenuLayer* main_menu_create(Window* window, MainMenuCallbacks_t callbacks);

void main_menu_destroy();


#endif
