# Flappy Bird

This is a flappy bird clone I made in C using SDL2 library. I made it so that I could dive deeper into game development and this seemed like the perfect project to do so. 

![Gameplay screenshot](screenshot.png)

## Features

- High score that is saved between runs
- Flapping animation
- Sound effects for flapping, scoring and crashing
- Scrolling ground and drifting clouds
- Start screen and instant restart

## Controls

- Space: Start and Jump
- R: Restart the game

## Build and run

Install the libraries (Ubuntu / WSL):

```
sudo apt install build-essential libsdl2-dev libsdl2-image-dev libsdl2-ttf-dev libsdl2-mixer-dev
```

Compile and run:

```
make
./flappybird
```

## What I learned

- I learnt how a game loop works and how it reads input to give an appropriate result. It was way harder than I thought, but it was fun to learn.
- While building the logic, I ran into a bug where my downwards velocity kept increasing uncontrollably, resulting in my bird going out of bounds. It took me hours and hours to figure out. It was annoying, but it was a good feeling when I finally patched it. The problem was that I was applying gravity after updating the position, which allowed the velocity to increase by 1 after every bounce (which I later removed and added game over for hitting the bottom).
- I also learnt how a project can be split into multiple files, how data can be stored and read later, and how clashing names can completely break a program.

## Credits

Font: Press Start 2P, licensed under SIL Open Font License (see OFL.txt)

## Known issues

- Sound effects have a slight delay when running under WSL (not fixed yet).