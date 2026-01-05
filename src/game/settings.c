/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   settings.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybouryal <ybouryal@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/03 23:39:26 by ybouryal          #+#    #+#             */
/*   Updated: 2026/01/04 01:47:45 by ybouryal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "settings.h"

void	settings_init(t_settings *set)
{
	set->win_w = CUB3D_WINDOW_WIDTH;
	set->win_h = CUB3D_WINDOW_HEIGHT;
	set->fps = CUB3D_FPS;
	set->tile_size = CUB3D_TILE_SIZE;
	set->max_textures = CUB3D_MAX_TEXTURES;
	set->strip_width = CUB3D_WALL_STRIP_WIDTH;
	set->mov_speed = CUB3D_MOVE_SPEED;
	set->frame_time = 1000 / set->fps;
	set->rot_speed = CUB3D_ROT_SPEED * (PI / 180);
	set->fov_angle = CUB3D_FOV_ANGLE * (PI / 180);
	set->num_rays = (int)(set->win_w / set->strip_width);
	if (set->num_rays > CUB3D_MAX_RAYS)
		set->num_rays = CUB3D_MAX_RAYS;
}
