#ifndef MAINMENU_H
#define MAINMENU_H

#include <pebble.h>

#include "AutoMenu.h"

AutoMenuLayer_t* main_menu_create(Window* window);

void main_menu_destroy();

#endif
