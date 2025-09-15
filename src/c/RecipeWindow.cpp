#include "RecipeWindow.hpp"

using namespace Pebble;

RecipeWindow::RecipeWindow(const char* recipe_id) {

}


void RecipeWindow::OnLoad() {
	menuLayer = new ChoiceLayer(*this, "Name", {
		{
			"Ingredient 1",
			NULL,
			NULL,
			NULL
		}
	});
	
	menuLayer->Reload();
	AddChild(*menuLayer);
} 
