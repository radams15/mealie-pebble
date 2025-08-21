#include "ChoiceLayer.hpp"

using namespace Pebble;

ChoiceLayer::ChoiceLayer(Pebble::Window& window, const char* name, std::vector<SimpleMenuItem> items)
    : Pebble::SimpleMenuLayer(window, sections, 1), choiceItems(items) {


    strncpy(sectionName, name, strlen(name));

    sections[0].title = (const char*) sectionName;
    Reload();
};

void ChoiceLayer::Add(SimpleMenuItem item) {
    choiceItems.push_back(item);
}

void ChoiceLayer::Reload() {
    sections[0].items = choiceItems.data();
    sections[0].num_items = choiceItems.size();
    menu_layer_reload_data((::MenuLayer*) menu_layer_);
}

namespace std {
	void __throw_bad_alloc()
	{
		// Do nothing, please don't bad alloc!
        for(;;) {}
	}
}
