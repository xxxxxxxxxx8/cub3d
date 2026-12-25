# cub3d

A 3D maze drawn without a 3D library. Everything on the screen is worked out in C, one column of pixels at a time, the way Wolfenstein 3D did it in 1992.

![Walking in a circle through the maze](docs/walk.webp)

**[Play it in your browser](https://xxxxxxxxxx8.github.io/cub3d/)**, on a computer or a phone.

## Build it on Linux

```bash
sudo apt install gcc make git libx11-dev libxext-dev
git clone https://github.com/xxxxxxxxxx8/cub3d.git
cd cub3d
make
./cub3d maps/ring.cub
```

The first `make` also downloads [MiniLibX](https://github.com/42paris/minilibx-linux), the small window library used at 42.

| Keys | |
|---|---|
| <kbd>W</kbd> <kbd>S</kbd> or <kbd>↑</kbd> <kbd>↓</kbd> | Walk forward and back |
| <kbd>A</kbd> <kbd>D</kbd> | Step to the side |
| <kbd>←</kbd> <kbd>→</kbd> | Look around |
| <kbd>Esc</kbd> or <kbd>Q</kbd> | Leave |

## Draw your own map

A map is a text file. It names four wall pictures, a floor colour and a ceiling colour, and then draws the maze.

```
NO textures/wall_NO.xpm
SO textures/wall_SO.xpm
WE textures/wall_WE.xpm
EA textures/wall_EA.xpm

F 43,47,60
C 18,20,46

1111111
1000001
10N0101
1000001
1111111
```

`1` is a wall and `0` is floor. `N`, `S`, `E` or `W` is where you start and which way you face. The walls have to go all the way around. If they do not, the game tells you: `Map not closed`.

## How it works

1. Every column of the window sends out one ray, 1920 of them across a 60 degree view.
2. A ray does not creep forward pixel by pixel. It jumps from one grid line to the next, once along the horizontal lines and once along the vertical ones, and keeps the nearer wall.
3. The distance is multiplied by the cosine of the ray's angle from the middle of the view. Without that step, straight walls bulge like in a fisheye lens.
4. A near wall becomes a tall strip and a far wall a short one. The exact point the ray hit decides which column of the picture to stretch over it.
5. Walls get darker with distance, and walls facing east or west are a little darker than the others, so corners stand out.

| Folder | What is in it |
|---|---|
| `src/parser` | Reads the map and refuses bad ones |
| `src/ray.c`, `src/hit.c` | Finds the wall for every ray |
| `src/draw.c`, `src/render.c` | Turns distances into pictures |
| `src/arena` | One block of memory for the whole game, so leaving is one call |
| `web` | The browser version |

## The browser version

The game itself is not rewritten. `web/` contains a second MiniLibX: `mlx_web.c` keeps the images, and `mlx.js` puts them on a canvas. Zig compiles the rest to WebAssembly.

```bash
pip install ziglang
web/build.sh
python3 -m http.server --directory site
```

## Good reading

- [Raycasting, explained](https://radians-and-pi-visualized-for-cub3.vercel.app/), my own guide, with drawings you can play with
- [Lode's raycasting tutorial](https://lodev.org/cgtutor/raycasting.html), the usual starting point
- [Permadi's tutorial](https://permadi.com/1996/05/ray-casting-tutorial-table-of-contents/), slower, with drawings
- [Game Engine Black Book: Wolfenstein 3D](https://fabiensanglard.net/gebbwolf3d/), how the original worked
- [MiniLibX guide](https://harm-smits.github.io/42docs/libs/minilibx)

## Credits

A project for two at [1337](https://1337.ma), the 42 school in Morocco. [ybouryal](https://github.com/0-x-joseph) wrote the engine, the raycasting and the rendering. I did the parser, the textures, the maps and the final polish.
