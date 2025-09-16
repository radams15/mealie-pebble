#ifndef APICLIENT_H
#define APICLIENT_H

#include "AppMessage.hpp"

class ApiClient : public Pebble::AppMessage {
private:
	
public:
	
	void requestRecipe(const char* recipe_id);
	
	void InboxReceived(Pebble::AMDictionary dict) override;
};


#endif
