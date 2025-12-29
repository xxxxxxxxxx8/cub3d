/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   common.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybouryal <ybouryal@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/17 10:19:43 by ybouryal          #+#    #+#             */
/*   Updated: 2025/12/18 16:21:05 by ybouryal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef COMMON_H
#define COMMON_H

#define PI 3.1415926535
#define MAX_ARENA_SIZE (256 * 100)

#define CUB3D_FPS 60
#define CUB3D_FRAME_TIME (1000 / CUB3D_FPS)
#define CUB3D_MAX_TEXTURES 4
#define CUB3D_WINDOW_TITLE "*cub3d*"
#define CUB3D_TILE_SIZE 32
#define CUB3D_NUM_ROWS 12
#define CUB3D_NUM_COLS 15
#define CUB3D_WALL_STRIP_WIDTH 1
#define CUB3D_FOV_ANGLE (60 * (PI / 180)) // radian

// #define CUB3D_WINDOW_HEIGHT (CUB3D_TILE_SIZE * CUB3D_NUM_ROWS)
// #define CUB3D_WINDOW_WIDTH (CUB3D_TILE_SIZE * CUB3D_NUM_COLS)

#define CUB3D_WINDOW_HEIGHT 1080
#define CUB3D_WINDOW_WIDTH 1920

#define CUB3D_NUM_RAYS (int)(CUB3D_WINDOW_WIDTH / CUB3D_WALL_STRIP_WIDTH)
#define CUB3D_MOVE_SPEED 2.5f
#define CUB3D_ROT_SPEED (3 * PI / 180)

#include "../libft/libft.h"
#include "arena/arena.h"
#include "graphics/graphics_types.h"

#include <assert.h>
#include <fcntl.h>
#include <limits.h>
#include <math.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

typedef struct s_input {
  int forward;
  int backward;
  int strafe_left;
  int strafe_right;
  int turn_left;
  int turn_right;
  int exit;
} t_input;

enum {
  GAME_OK = 0,
  GAME_ERR_PARAM,
  GAME_ERR_ARENA,
  GAME_ERR_WINDOW,
  GAME_ERR_IMAGE,
  GAME_ERR_MAP,
  GAME_ERR_PLAYER,
  GAME_ERR_TEXTURE,
  GAME_ERR_HOOKS
};

typedef struct s_ray {
  double ray_angle;
  double hit_x;
  double hit_y;
  double distance;
  int dir_up;
  int dir_down;
  int dir_right;
  int dir_left;
  int v_hit;
} t_ray;

typedef struct s_map {
  char **grid;
  int width;
  int height;
} t_map;

typedef struct s_player {
  double x;
  double y;
  double angle;
  double move_speed;
  double rot_speed;
} t_player;

typedef struct s_game {
  t_arena arena;
  t_window *screen;
  t_image *frame;
  t_map map;
  t_player player;
  t_texture texs[CUB3D_MAX_TEXTURES];
  int floor_color;
  int ceiling_color;
  t_ray rays[CUB3D_NUM_RAYS];
  t_input keys;
  int running;
} t_game;

#endif /* COMMON_H */
