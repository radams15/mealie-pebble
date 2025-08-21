#ifndef PEBBLE_CHOICELAYER_H
#define PEBBLE_CHOICELAYER_H

#include <pebble-cpp/pebble.hpp>
#include <vector>

namespace Pebble {

    class ChoiceLayer : public SimpleMenuLayer {
    public:
        ChoiceLayer(Window& window, const char* name, std::vector<SimpleMenuItem> items);

        void Add(SimpleMenuItem item);

        void Reload();
    private:
        std::vector<SimpleMenuItem> choiceItems; 
        char sectionName[32];

        SimpleMenuSection sections[1] = {
            (SimpleMenuSection){"", NULL, 0},
        };

    };

}

#endif
