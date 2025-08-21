
# aplite,basalt,chalk,diorite,emery
MODEL ?= basalt
PEBBLE ?= pebble

all: build

.PHONY: build
build:
	${PEBBLE} build

clean:
	rm -rf build

emu: 
	${PEBBLE} install --emulator ${MODEL}
logs:
	${PEBBLE} logs
