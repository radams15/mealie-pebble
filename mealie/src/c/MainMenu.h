#ifndef MAINMENU_H
#define MAINMENU_H

#include <pebble.h>

#include "AutoMenu.h"

typedef struct MainMenuCallbacks {
    menu_select_callback shopping_list_cb;
} MainMenuCallbacks_t;

AutoMenuLayer_t* main_menu_create(Window* window, MainMenuCallbacks_t callbacks);

void main_menu_destroy();

#endif
