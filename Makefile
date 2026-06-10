# Build explanation:
# -I./include      -> header files
# -L./lib          -> library files
# -lraylib         -> link Raylib
# -lm -ldl -lpthread -lrt -> required system libraries
# -Wl,-rpath,'$$ORIGIN/../lib'
#                  -> look for libraylib.so in ./lib at runtime
# -o ./build/main  -> output executable

main: ./src/main.c
	gcc -std=c99 -Wall \
		-I./include \
		-L./lib \
		-Wl,-rpath,'$$ORIGIN/../lib' \
		-o ./build/main ./src/main.c \
		-lraylib -lm -ldl -lpthread -lrt && ./build/main