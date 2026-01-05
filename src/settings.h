/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   settings.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybouryal <ybouryal@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/03 23:36:31 by ybouryal          #+#    #+#             */
/*   Updated: 2026/01/04 01:50:03 by ybouryal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SETTINGS_H
# define SETTINGS_H

# include "common.h"

# define CUB3D_WINDOW_WIDTH 1920
# define CUB3D_WINDOW_HEIGHT 1080
# define CUB3D_FPS 60
# define CUB3D_TILE_SIZE 32
# define CUB3D_MAX_TEXTURES 4
# define CUB3D_WALL_STRIP_WIDTH 1
# define CUB3D_FOV_ANGLE 60 // degrees
# define CUB3D_MOVE_SPEED 150
# define CUB3D_ROT_SPEED 90 // degree
# define CUB3D_MAX_RAYS 10000

typedef struct s_settings
{
	int		win_w;
	int		win_h;
	double	strip_width;
	int		num_rays;
	double	fov_angle;
	double	mov_speed;
	double	rot_speed;
	int		fps;
	int		tile_size;
	int		max_textures;
	int		frame_time;
}	t_settings;

void	settings_init(t_settings *set);

#endif /* SETTINGS_H */
