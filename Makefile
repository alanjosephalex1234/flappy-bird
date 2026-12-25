# Builds the game. "make" only recompiles if a file listed after the colon has changed.
# $$ passes a single $ to the shell, which runs pkg-config to get the SDL2 flags.
# The command line under the target must start with a tab, not spaces.

flappybird: main.c background.c background.h constants.h pipes.c pipes.h bird.h clouds.c clouds.h ground.c ground.h
	gcc main.c background.c pipes.c clouds.c ground.c -o flappybird $$(pkg-config --cflags --libs sdl2 SDL2_image SDL2_ttf SDL2_mixer)