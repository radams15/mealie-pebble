#include <pebble-cpp/pebble.hpp>
#include <vector>
#include "ChoiceLayer.hpp"
#include "AppMessage.hpp"
#include "RecipeWindow.hpp"

using namespace Pebble;

class MainWindow : public AppWindow {
protected:
    void OnLoad() {
        menuLayer = new ChoiceLayer(*this, "Name", {
            {
                "Title 3",
                "Subtitle 3",
                NULL,
                NULL
            }
        });
        menuLayer->Reload();
        AddChild(*menuLayer);
    } 
 
private:
    ChoiceLayer* menuLayer;
};

void makeRequest(AppMessage& appmessage) {
	AMDictionary testDict;
    testDict.Write(MESSAGE_KEY_REQUEST, "RECIPE_ID");
	testDict.Write(MESSAGE_KEY_RECIPE_ID, "classic-banoffee-pie");
    appmessage.OutboxSend();
}

 
MAIN {
    // MainWindow window;
	RecipeWindow window("classic-banoffee-pie");

    AppMessage appmessage;
    
    psleep(1000); // TODO: remove hack
    
    makeRequest(appmessage);

    window.StackPush(true);
    app_event_loop();
}

