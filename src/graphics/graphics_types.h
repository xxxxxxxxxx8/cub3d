/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   graphics_types.h                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybouryal <ybouryal@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/24 16:09:13 by ybouryal          #+#    #+#             */
/*   Updated: 2025/09/21 11:03:01 by ybouryal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GRAPHICS_TYPES
#define GRAPHICS_TYPES

#include <X11/keysym.h>
#include <minilibx-linux/mlx.h>

typedef struct s_image {
  char *addr;
  void *img;
  int bpp;
  int line_length;
  int endian;
  int height;
  int width;
} t_image;

typedef struct s_texture {
  t_image img;
  int width;
  int height;
} t_texture;

typedef struct s_window {
  void *display;
  void *window;
  t_image *image;
  int height;
  int width;
  char *title;
} t_window;

typedef enum e_key_event {
  KEY_ESCAPE = XK_Escape,
  KEY_Q = XK_q,
  KEY_A = XK_a,
  KEY_S = XK_s,
  KEY_D = XK_d,
  KEY_W = XK_w,
  KEY_UP = XK_Up,
  KEY_DOWN = XK_Down,
  KEY_LEFT = XK_Left,
  KEY_RIGHT = XK_Right,
  KEY_H = XK_h,
  KEY_J = XK_j,
  KEY_K = XK_k,
  KEY_L = XK_l
} t_key_event;

typedef struct s_event_handlers {
  int (*on_key_press)(int keycode, void *param);
  int (*on_key_release)(int keycode, void *param);
  int (*on_destroy)(void *param);
  int (*on_expose)(void *param);
  void *user_data;
} t_event_handlers;

#endif /* GRAPHICS_TYPES */
