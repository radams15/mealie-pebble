#include <pebble-cpp/pebble.hpp>
#include <vector>
#include "ChoiceLayer.hpp"
#include "AppMessage.hpp"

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


 
MAIN {
    MainWindow window;
    AppMessage appmessage;
    
    psleep(1000);
    
    AMDictionary testDict;
    testDict.Write(MESSAGE_KEY_temp, (uint32_t) 69);
    appmessage.OutboxSend();

    window.StackPush(true);
    app_event_loop();
}

