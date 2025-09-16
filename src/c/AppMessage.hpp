#ifndef PEBBLE_APPMESSAGE_H
#define PEBBLE_APPMESSAGE_H

#include <pebble-cpp/pebble.hpp>

namespace Pebble {
    class AMDictionary;
    class AMTuple;

    class AppMessage {
        public:
            AppMessage();

            virtual void InboxReceived(AMDictionary dict);
            void InboxReceived(DictionaryIterator *iterator);

            virtual void InboxDropped(AppMessageResult reason);

            virtual void OutboxFailed(DictionaryIterator *iterator, AppMessageResult reason);

            virtual void OutboxSent(AMDictionary dict);
            void OutboxSent(DictionaryIterator *iterator);
            
            virtual void OutboxSend();
            
            private:
    };


    class AMDictionary {
        public:
			AMDictionary();
            AMDictionary(DictionaryIterator* iterator);
            
            AMTuple Find(const uint32_t key);
            
			void Write(uint32_t key, const uint8_t* value, uint16_t size);
			void Write(uint32_t key, const char* value);
            void Write(uint32_t key, uint32_t value);
            void Write(uint32_t key, int32_t value);


        private:
            DictionaryIterator* _dictIt;
    };

    class AMTuple {
        public:
            AMTuple(Tuple* tuple);

            inline explicit operator char*() const { return (char*) _tuple->value->cstring; }
            inline explicit operator int() const { return (int32_t) _tuple->value->int32; }
            inline explicit operator uint8_t*() const { return (uint8_t*) _tuple->value->data; }

        private:
            Tuple* _tuple;
    };
}

#endif
