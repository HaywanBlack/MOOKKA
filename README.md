# MOOKKA
 
**MOOKKA is almost a cow simulator. Do the things a cow does every day, or maybe something more...**
 
I'm an IT student who decided to build a game from scratch in C in my free time. I wanted to make a simple and fun game to improve my skills and learn more about my current favorite programming language, C. That's why I didn't use AI to write the code, and I'm not using it now.
 
Since I'm still learning, I know the code isn't well optimized and there is a lot I can improve. That's why I wanted to share the project on GitHub: perhaps someone with more experience would like to give me advice and help me level up my skills.



 
***Preliminary notes***
 
*Before explaining the code, I want to apologize to everyone who isn't Italian for using Italian words in it. I will translate or explain in English everything I can. If you have any questions, feel free to ask anything: I'll be happy to answer. Sorry again!*



![First time with multiple enemies on screen](MOOKKA/sreenshots/prima_volta_tanti_nemici.png)
First time with multiple enemies on screen





## Features
 
What's included:
 
- Raycasting engine written from scratch
- 5 weapons (axe, gun, double gun, rifle, MOOZOKA)
- Enemies and collectibles rendered in the game world
- 3 levels
- Main menu and pause menu
- Beatable levels: kill all the enemies and reach a specific area of the map to pass the level
## Requirements
 
1. A C compiler. I use the `gcc` command, but on macOS it is actually a shortcut for clang, so the game is tested with clang on macOS.
2. The Allegro library: [Allegro 5 download](https://liballeg.org/download.html).
3. `pkg-config`, which the build command below uses to find Allegro.
## Build and run
 
Build:
 
```bash
gcc main.c -o MOOKKA \
$(pkg-config --cflags --libs allegro-5 allegro_main-5 allegro_image-5 allegro_primitives-5 allegro_font-5)
```
 
Run:
 
```bash
./MOOKKA
```
 
## Controls
 
- Forward: W
- Left: A
- Right: D
- Backwards: S
- Look around: mouse
- Fire: right mouse click
- Axe: 1
- Gun: 2
- Double gun: 3
- Rifle: 4
- MOOZOKA: 5
## Project status
 
The project is still a work in progress. For now there are lots of bugs and things that aren't finished yet.
 
A small note: if you run the game on a secondary display, the mouse will glitch and you won't be able to play. I'm sorry about that, I'm still trying to find out why it happens.
 
My short-term goals:
 
- GUI
- Textures
- Settings

My long-term goals:
 
- More enemies
- More levels
- Cutscenes
- Music and sound effects

These goals could change in the future, because maybe I'll have other ideas or find more bugs to fix.

![Flying cow](MOOKKA/sreenshots/mucca_bug_stretchata.png)
flying cow (funny bug), a little leak of the next update
 
## Project structure
 
The game is divided into two parts: one handles the input, the other one draws all the changes.
 
There are lots of functions, but I want to focus on the most important one:
 
- **Raycasting**: this is the heart of the game. Without it nothing would be rendered. How does it work? The map is a 32x32 array with 0 for empty spaces and 1 for walls. The function "shoots" a line that goes straight until it hits a wall (or goes out of the map, or reaches the distance limit). After that, the distance the line traveled is saved in another array. This is repeated N times until the new array is full of distances. This new array is like a "photo" of what the player sees, and it is passed to the function `disegna` (draw) to be drawn.
If you have questions about the functions, just ask me and I'll be happy to answer.
 
## Contributing
 
This project is first of all a way to train my reasoning and my programming skills (that's why I'm writing everything by hand, besides the fact that I'm not into vibe coding and having AI write the whole program for me).
 
Advice and ideas are very welcome: if you see a way to make the code more optimized, clearer or more correct, I'd be very happy to hear it.
 
The way I prefer is to open an Issue explaining what you would change and, above all, why (for example, "this can be avoided because..."). That way I can understand the reasoning and make the change myself.
 
If you'd rather propose code directly, you can open a pull request: I'll be glad to take a look.
 
## License
 
Distributed under the MIT License (see the `LICENSE` file).
 
