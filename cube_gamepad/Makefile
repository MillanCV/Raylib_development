TARGET  = cube_gamepad
SRC     = cube_gamepad.c
HTML    = index.html

CC      = gcc
EMCC    = emcc

RAYLIB_NATIVE   = $(shell pkg-config --libs --cflags raylib)
RAYLIB_WASM_INC = ../raylib/build_wasm/raylib/include
RAYLIB_WASM_LIB = ../raylib/build_wasm/raylib/libraylib.a
EMSDK_ENV       = $(HOME)/emsdk/emsdk_env.sh

OUT_NATIVE = build/raspberry
OUT_WEB    = build/web

.PHONY: all native web clean

all: native

native:
	mkdir -p $(OUT_NATIVE)
	$(CC) $(SRC) -o $(OUT_NATIVE)/$(TARGET) $(RAYLIB_NATIVE) -lm -ldl -lpthread
	cp -r resources $(OUT_NATIVE)/

web:
	mkdir -p $(OUT_WEB)
	bash -c "source $(EMSDK_ENV) && $(EMCC) $(SRC) \
		-o $(OUT_WEB)/$(TARGET).js \
		-I $(RAYLIB_WASM_INC) \
		$(RAYLIB_WASM_LIB) \
		-s USE_GLFW=3 \
		-s ASYNCIFY \
		-s TOTAL_MEMORY=67108864 \
		--preload-file resources \
		-DPLATFORM_WEB \
		-Os"
	cp $(HTML) $(OUT_WEB)/index.html

clean:
	rm -rf build/
