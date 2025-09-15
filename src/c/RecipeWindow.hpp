#ifndef PEBBLE_RECIPEWINDOW_H
#define PEBBLE_RECIPEWINDOW_H

#include <pebble-cpp/pebble.hpp>

#include "ChoiceLayer.hpp"

namespace Pebble {

class RecipeWindow : public AppWindow {
public:
	RecipeWindow(const char* recipe_id);
	
protected:
    void OnLoad();
 
private:
    ChoiceLayer* menuLayer;
};
}

#endif
