flappybird: main.c
	gcc main.c -o flappybird $$(pkg-config --cflags --libs sdl2 SDL2_image SDL2_ttf)