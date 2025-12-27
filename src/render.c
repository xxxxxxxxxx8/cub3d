/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybouryal <ybouryal@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/21 11:12:12 by ybouryal          #+#    #+#             */
/*   Updated: 2025/12/18 16:20:26 by ybouryal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "render.h"
#include "graphics/window.h"
#include "map.h"
#include "player.h"
#include "ray.h"
#include "utils.h"
#include <stdio.h>

/*draw ceiling + floor*/

static void render_floor_ceiling(t_game *game)
{
	int mid;
	int x;
	int ceil_y[2];
	int floor_y[2];

	mid = CUB3D_WINDOW_HEIGHT /2;
	ceil_y[0] = 0;
	ceil_y[1] = mid;
	floor_y[0] = mid;
	floor_y[1] =  CUB3D_WINDOW_HEIGHT ;

	 x = 0;
	 while(x < CUB3D_WINDOW_WIDTH)
	{
		image_draw_vline(game->frame , x , ceil_y,game->ceiling_color);
		image_draw_vline(game->frame , x , floor_y,game->floor_color);
		x++;
	} 
}
/*helper to get projection plan 
player (eye)    proj distance      screen plane
     P  ----------------------->  | screen |
If proj is bigger → walls appear “zoomed in”
If proj is smaller → walls appear “zoomed out”
*/
static double get_proj_plane(void)
{
	return (CUB3D_WINDOW_WIDTH / 2.0) / tan(CUB3D_FOV_ANGLE / 2.0);
}
/*keep value inside screan*/
static int clamp(int v , int min , int max)
{
	if(v < min) return min;
	if(v > max) return max;
	return v;
}
/*helper to fix fish-eye distance 
               ray (diagonal)
P --------------->\      wall
                   \_____
distance along ray is longer than perpendicular distance
*/
static double get_corrected_dist(t_game *game , t_ray *ray)
{
	return ray->distance * cos(ray->ray_angle - game->player.angle);
}

static void get_wall_bounds(double dist , double proj , int *top , int *bottom , double *wall_h)
{
	if(dist < 0.0001)
		dist = 0.0001;
	*wall_h = (CUB3D_TILE_SIZE / dist) * proj;

	*top = (int)(CUB3D_WINDOW_HEIGHT / 2.0 - *wall_h / 2.0);
	*bottom = (int)(CUB3D_WINDOW_HEIGHT / 2.0 + *wall_h / 2.0);

	*top = clamp(*top, 0, CUB3D_WINDOW_HEIGHT);
	*bottom = clamp(*bottom, 0, CUB3D_WINDOW_HEIGHT);
	if (*bottom <= *top)
		*bottom = *top + 1;

}

/*draw one virtical strip*/
static void draw_wall_strip(t_game *game, int x_start, int y0, int y1, int color)
{
	int x;
	int y[2];

	y[0] = y0;
	y[1] = y1;
	x = x_start;
	while (x < x_start + CUB3D_WALL_STRIP_WIDTH && x < CUB3D_WINDOW_WIDTH)
	{
		image_draw_vline(game->frame, x, y, color);
		x++;
	}
}
////////////////texter///////////////////////
/*stup diraction u need */
static t_texture *pick_wall_texture(t_game *game , t_ray *ray)
{
	if(ray->v_hit)
	{
		if(ray->dir_right)
			return(&game->texs[0]); //EA
		else
			return(&game->texs[1]);	//WE
	}
	else
	{
		if(ray->dir_down)
			return(&game->texs[2]); //SO
		else
			return(&game->texs[3]); //NO
	}
}

/*flip texter and find offset*/
static int get_wall_tex_x(t_texture *tex, t_ray *ray)
{
	int offset;
	int tex_x;

	if (ray->v_hit)
		offset = (int)ray->hit_y;
	else
		offset = (int)ray->hit_x;

	offset = offset % CUB3D_TILE_SIZE;
	if (offset < 0)
		offset += CUB3D_TILE_SIZE;

	tex_x = offset * tex->width / CUB3D_TILE_SIZE;

	if (ray->v_hit && ray->dir_left)
		tex_x = tex->width - 1 - tex_x;
	if (!ray->v_hit && ray->dir_up)
		tex_x = tex->width - 1 - tex_x;
	return tex_x;
}

/*draw one texterd coulmn*/
static void draw_textured_column(t_game *game, t_texture *tex, int x,
		int top, int bottom, int tex_x, double wall_h)
{
	double wall_top;
	double tex_step;
	double tex_pos;
	int y;

	wall_top = (CUB3D_WINDOW_HEIGHT / 2.0) - (wall_h / 2.0);
	tex_step = (double)tex->height / wall_h;
	tex_pos = (top - wall_top) * tex_step;
	y = top;
	while (y < bottom)
	{
		int tex_y = (int)tex_pos;
		if (tex_y < 0)
			tex_y = 0;
		if (tex_y >= tex->height)
			tex_y = tex->height - 1;
		image_draw_pixel(game->frame, x, y, texture_get_pixel(tex, tex_x, tex_y));
		tex_pos += tex_step;
		y++;
	}
}
/*draw striop (width)*/
static void draw_wall_strip_textured(t_game *game, t_ray *ray, int x_start,
		int top, int bottom, double wall_h)
{
	t_texture *tex;
	int tex_x;
	int x;
	int x_end;

	tex = pick_wall_texture(game, ray);
	tex_x = get_wall_tex_x(tex, ray);
	x = x_start;
	x_end = x_start + CUB3D_WALL_STRIP_WIDTH;
	if (x_end > CUB3D_WINDOW_WIDTH)
		x_end = CUB3D_WINDOW_WIDTH;
	while (x < x_end)
	{
		draw_textured_column(game, tex, x, top, bottom, tex_x, wall_h);
		x++;
	}
}
///////////////////////////////////////
/*fake 3d*/
static void render_walls_3d(t_game *game)
{
	int i ;
	double proj;

	proj = get_proj_plane();
	i = 0;
	while(i < CUB3D_NUM_RAYS)
	{
		t_ray *ray = &game->rays[i];
		double dist = get_corrected_dist(game,ray);
		int top;
		int bottom;
		int color;
		double wall_h;
		int x;
		get_wall_bounds(dist,proj,&top,&bottom,&wall_h);
		//color = ray->v_hit ? 0xFF4ADE80 : 0xFF60A5FA; /* just colors */
		x = i * CUB3D_WALL_STRIP_WIDTH;
		//draw_wall_strip(game,x,top,bottom,color);	
		draw_wall_strip_textured(game,ray,x,top,bottom,wall_h);
		i++;
	}
}





void	game_update(t_game *game, long delta_time)
{
	player_update(game, (double)delta_time);
	cast_all_rays(game);
}

int	game_loop(void *data)
{
	static long	last_time = 0;
	long		now;
	long		delta_time;
	t_game		*game;

	game = (t_game *)data;
	if (game->keys.exit)
		return (window_stop(game->screen), 0);
	now = get_current_time_ms();
	delta_time = now - last_time;
	if (delta_time < CUB3D_FRAME_TIME)
		return (0);
	last_time = now;
	game_update(game, delta_time);
	game_render(game);
	return (0);
}

void	game_render(t_game *game)
{
	window_clear_image(game->screen);
	render_floor_ceiling(game);
	render_walls_3d(game);
	//map_render(game, &game->map);
	//player_render(game, &game->player);
	//rays_render(game);
	window_display_image(game->screen, game->frame);
}

void	map_render(t_game *game, t_map *map)
{
	int	col;
	int	row;
	int	x;
	int	y;

	col = 0;
	while (col < map->width)
	{
		row = 0;
		while (row < map->height)
		{
			x = col * CUB3D_TILE_SIZE;
			y = row * CUB3D_TILE_SIZE;

			if (map_wall_at(map, x, y))
				image_draw_tile(game->frame, x, y, 0xFF000000); // black for wall
			else
				image_draw_tile(game->frame, x, y, 0xFFFFFFFF); // white for empty space
			row++;
		}
		col++;
	}
}

#define PLAYER_SIZE 5

void	player_render(t_game *game, t_player *player)
{
	int	i;
	int	j;
	int	start_x = player->x - PLAYER_SIZE;
	int	end_x   = player->x + PLAYER_SIZE;
	int	start_y = player->y - PLAYER_SIZE;
	int	end_y   = player->y + PLAYER_SIZE;

	for (i = start_x; i <= end_x; i++)
	{
		for (j = start_y; j <= end_y; j++)
		{
			if (i >= 0 && i < game->map.width * CUB3D_TILE_SIZE &&
			    j >= 0 && j < game->map.height * CUB3D_TILE_SIZE)
			{
				image_draw_pixel(game->frame, i, j, 0xFFFFA500); // pink player
			}
		}
	}
}

void	rays_render(t_game *game)
{
	int		i;
	double	dx;
	double	dy;
	double	x;
	double	y;
	double	steps;

	i = 0;
	while (i < CUB3D_NUM_RAYS)
	{
		dx = game->rays[i].hit_x - game->player.x;
		dy = game->rays[i].hit_y - game->player.y;

		steps = fmax(fabs(dx), fabs(dy));
		dx /= steps;
		dy /= steps;

		x = game->player.x;
		y = game->player.y;

		while (steps-- > 0)
		{
			image_draw_pixel(game->frame, (int)x, (int)y, 0xFF0000FF);
			x += dx;
			y += dy;
		}
		i++;
	}
}
