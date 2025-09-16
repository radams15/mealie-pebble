#include <pebble-cpp/pebble.hpp>
#include <vector>
#include "ChoiceLayer.hpp"
#include "AppMessage.hpp"
#include "RecipeWindow.hpp"
#include "ApiClient.hpp"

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

void makeRequest(ApiClient& client) {
	client.requestRecipe("classic-banoffee-pie");
}

 
MAIN {
    MainWindow window;
	// RecipeWindow window("classic-banoffee-pie");

    ApiClient client;
    
    psleep(1000); // TODO: remove hack
    
    makeRequest(client);

    window.StackPush(true);
    app_event_loop();
}

