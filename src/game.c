/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   game.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybouryal <ybouryal@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/21 02:08:06 by ybouryal          #+#    #+#             */
/*   Updated: 2025/12/18 16:20:49 by ybouryal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "game.h"
#include "arena/arena.h"
#include "graphics/graphics.h"
#include "graphics/image.h"
#include "graphics/window.h"
#include "hooks.h"
#include "parser/parser.h"
#include "graphics/texture.h"
#include "render.h"
#include <assert.h>

int	window_init(t_window *w);

int	image_init(t_window *w, t_image *img);

int	game_init(t_parser_data *p_data, t_game *game)
{
	// if (!game || !p_data)
	// 	return (GAME_ERR_PARAM);
	assert(game != NULL);
	assert(p_data != NULL);
	if (arena_create(&game->arena, MAX_ARENA_SIZE, 0) != ARENA_OK)
		return (GAME_ERR_ARENA);
	if (map_init(p_data, &game->map) != 0)
		return (GAME_ERR_MAP);
	if (player_init(p_data, &game->player) != 0)
		return (GAME_ERR_PLAYER);
	game->floor_color = 0xFF000000 | p_data->flor.rgb;
	game->ceiling_color = 0xFF000000 | p_data->ceiling.rgb;
	game->screen = arena_alloc(&game->arena, sizeof(t_window));
	if (window_init(game->screen) != 0)
		return (GAME_ERR_WINDOW);
	game->frame = arena_alloc(&game->arena, sizeof(t_image));
	if (image_init(game->screen, game->frame) != 0)
		return (GAME_ERR_IMAGE);
	if (texture_load_xpm(game->screen, p_data->ea_tex.path, &game->texs[0]) != 0
		|| texture_load_xpm(game->screen, p_data->we_tex.path, &game->texs[1]) != 0
		|| texture_load_xpm(game->screen, p_data->so_tex.path, &game->texs[2]) != 0
		|| texture_load_xpm(game->screen, p_data->no_tex.path, &game->texs[3]) != 0)
		return (GAME_ERR_TEXTURE);
	if (set_hooks(game) != 0)
		return (GAME_ERR_HOOKS);
	window_renderer_register(game->screen, game_loop, game);
	return (GAME_OK);
}

int	game_run(t_game *game)
{
	// if (!game)
	// 	return (GAME_ERR_PARAM);
	assert(game != NULL);
	window_run(game->screen);
	return (GAME_OK);
}

int	window_init(t_window *w)
{
	// if (!w)
	// 	return (GAME_ERR_PARAM);
	assert(w != NULL);
	w->display = graphics_init();
	if (!w->display)
		return (GAME_ERR_WINDOW);
	w->height = CUB3D_WINDOW_HEIGHT;
	w->width = CUB3D_WINDOW_WIDTH;
	w->title = CUB3D_WINDOW_TITLE;
	return (window_create(w));
}

int	image_init(t_window *w, t_image *img)
{
	if (!img || !w)
		return (GAME_ERR_PARAM);
	img->img = NULL;
	img->height = CUB3D_WINDOW_HEIGHT;
	img->width = CUB3D_WINDOW_WIDTH;
	return (image_create(w, img));
}
