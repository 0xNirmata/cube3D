# cube3D

English | [Français](README.fr.md)

A first-person view of a maze read from a map file, rendered by raycasting in C with MiniLibX.

## Context

This is a project from the 42 curriculum, done in a team of two.

## How it works

The program takes a `.cub` file. Before the map, it gives four wall textures (`NO`, `SO`, `WE`, `EA`, each a path to a 128x128 XPM file) and the floor and ceiling colours (`F`, `C`, each as `R,G,B`). The map is a grid where `1` is a wall, `0` is floor and `N`, `S`, `E` or `W` is the single spawn point and the direction the player faces. Spaces are allowed for irregular shapes.

To check that the map is closed, the program adds a border around it and runs a recursive flood fill from the spawn point. If the fill reaches the border or the padding after a short line, the map is rejected.

Each frame, one ray is cast for every column of the 1920x1080 window. A DDA (Digital Differential Analyzer) walks the ray from grid line to grid line until it hits a wall. The perpendicular distance to that wall sets the height of the column, which avoids the fisheye effect. The texture depends on the side of the cell that was hit and on the ray direction, and the east and west faces are darkened.

The pistol sprite, a crosshair and a frame-per-second counter are drawn over the view. The player cannot move into a wall cell.

## Dependencies

- Linux with an X11 display
- `gcc` and a C compiler available as `cc`
- `make`, `ar`
- `git` and network access for the first build
- X11 and Xext development libraries
- MiniLibX (`minilibx-linux`), downloaded by the Makefile

## Build and usage

```sh
make
```

The first `make` clones [minilibx-linux](https://github.com/42Paris/minilibx-linux) into `minilibx-linux/` and compiles it, with its output hidden. If that compilation fails, run `make fclean` before trying again.

`make clean` removes `obj/`. `make fclean` also removes the executable, the build output of `libft/` and the `minilibx-linux/` directory. `make re` rebuilds from scratch.

Run the program from the repository root, because texture paths are relative to it.

```
./cub3D map.cub
```

A rectangular room with a few inner walls, the player facing east:

```sh
./cub3D maps/noclip_wall.cub
```

A map with an irregular outline:

```sh
./cub3D maps/tests.cub
```

A map containing the character `3`, which is rejected with an error:

```sh
./cub3D maps/error.cub
```

| Key                                | Action                    |
| ---------------------------------- | ------------------------- |
| `W` or up arrow, `S` or down arrow | move forward, backward    |
| `A`, `D`                           | strafe left, right        |
| left arrow, right arrow            | turn                      |
| space                              | play the pistol animation |
| `Esc` or closing the window        | quit                      |
