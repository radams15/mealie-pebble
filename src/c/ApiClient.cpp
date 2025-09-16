#include "ApiClient.hpp"


void ApiClient::requestRecipe(const char* recipe_id) {
	Pebble::AMDictionary dict;
	
    dict.Write(MESSAGE_KEY_REQUEST, "RECIPE_ID");
	dict.Write(MESSAGE_KEY_RECIPE_ID, recipe_id);
    OutboxSend();
}


void ApiClient::InboxReceived(Pebble::AMDictionary dict) {
	APP_LOG(APP_LOG_LEVEL_ERROR, "Message received (Custom Handler)");
}
