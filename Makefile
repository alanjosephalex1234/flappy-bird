flappybird: main.c background.c background.h
	gcc main.c background.c -o flappybird $$(pkg-config --cflags --libs sdl2 SDL2_image SDL2_ttf)