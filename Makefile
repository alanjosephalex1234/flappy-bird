flappybird: main.c background.c background.h constants.h pipes.c pipes.h bird.h
	gcc main.c background.c pipes.c -o flappybird $$(pkg-config --cflags --libs sdl2 SDL2_image SDL2_ttf SDL2_mixer)