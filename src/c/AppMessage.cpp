#include "AppMessage.hpp"

#include <pebble.h>

using namespace Pebble;

const int inbox_size = 128;
const int outbox_size = 128;

static void inbox_received_callback(DictionaryIterator *iterator, void *context);
static void inbox_dropped_callback(AppMessageResult reason, void *context);
static void outbox_failed_callback(DictionaryIterator *iterator, AppMessageResult reason, void *context);
static void outbox_sent_callback(DictionaryIterator *iterator, void *context);


AppMessage::AppMessage() {
    app_message_set_context((void*) this);

    // Register callbacks
    app_message_register_inbox_received(inbox_received_callback);
    app_message_register_inbox_dropped(inbox_dropped_callback);
    app_message_register_outbox_failed(outbox_failed_callback);
    app_message_register_outbox_sent(outbox_sent_callback);

    app_message_open(inbox_size, outbox_size);
}


void AppMessage::InboxReceived(DictionaryIterator *iterator) {
    InboxReceived(AMDictionary(iterator));
}

void AppMessage::InboxReceived(AMDictionary dict) {
  APP_LOG(APP_LOG_LEVEL_ERROR, "Message received!");

  static char buffer[16];
  snprintf(buffer, 16, "Data: %d", (int) dict.Find(MESSAGE_KEY_temp));
  APP_LOG(APP_LOG_LEVEL_ERROR, buffer);
  APP_LOG(APP_LOG_LEVEL_ERROR, (char*) dict.Find(MESSAGE_KEY_hello));
}

void AppMessage::OutboxSent(AMDictionary dict) {
  APP_LOG(APP_LOG_LEVEL_INFO, "Outbox send success!");
}

void AppMessage::InboxDropped(AppMessageResult reason) {
  APP_LOG(APP_LOG_LEVEL_ERROR, "Message dropped!");
}

void AppMessage::OutboxFailed(DictionaryIterator *iterator, AppMessageResult reason) {
  APP_LOG(APP_LOG_LEVEL_ERROR, "Outbox send failed!");
}

void AppMessage::OutboxSent(DictionaryIterator *iterator) {
  OutboxSent(AMDictionary(iterator));
}

void AppMessage::OutboxSend() {
  app_message_outbox_send();
}




AMDictionary::AMDictionary(DictionaryIterator* iterator)
	: _dictIt(iterator) {
		
}

AMDictionary::AMDictionary() {
	app_message_outbox_begin(&_dictIt);   
}

AMTuple AMDictionary::Find(const uint32_t key) {
	Tuple* tuple = dict_find(_dictIt, key);
	
	if(tuple == NULL) {
		APP_LOG(APP_LOG_LEVEL_ERROR, "Tuple find error!");
		for(;;);
	} else {
		return AMTuple(tuple);
	}
}

void AMDictionary::Write(uint32_t key, const uint8_t* value, uint16_t size) {
	dict_write_data(_dictIt, key, value, size);
}

void AMDictionary::Write(uint32_t key, const char* value) {
	dict_write_cstring(_dictIt, key, value);
}

void AMDictionary::Write(uint32_t key, uint32_t value) {
	dict_write_uint32(_dictIt, key, value);
}

void AMDictionary::Write(uint32_t key, int32_t value) {
	dict_write_int32(_dictIt, key, value);
}





AMTuple::AMTuple(Tuple* tuple) : _tuple(tuple) {

}


// Callback helpers

static void inbox_received_callback(DictionaryIterator *iterator, void *context) {
    ((AppMessage*)context)->InboxReceived(iterator);
}

static void inbox_dropped_callback(AppMessageResult reason, void *context) {
    ((AppMessage*)context)->InboxDropped(reason);
}

static void outbox_failed_callback(DictionaryIterator *iterator, AppMessageResult reason, void *context) {
    ((AppMessage*)context)->OutboxFailed(iterator, reason);
}


static void outbox_sent_callback(DictionaryIterator *iterator, void *context) {
    ((AppMessage*)context)->OutboxSent(iterator);
}
