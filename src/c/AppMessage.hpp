#ifndef PEBBLE_APPMESSAGE_H
#define PEBBLE_APPMESSAGE_H

#include <pebble-cpp/pebble.hpp>

namespace Pebble {
    class AMDictionary;
    class AMTuple;

    class AppMessage {
        public:
            AppMessage();

            void InboxReceived(AMDictionary dict);
            void InboxReceived(DictionaryIterator *iterator);

            void InboxDropped(AppMessageResult reason);

            void OutboxFailed(DictionaryIterator *iterator, AppMessageResult reason);

            void OutboxSent(AMDictionary dict);
            void OutboxSent(DictionaryIterator *iterator);
        private:

    };


    class AMDictionary {
        public:
            AMDictionary(DictionaryIterator* iterator);
            AMTuple Find(const uint32_t key);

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
