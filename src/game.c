/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   game.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybouryal <ybouryal@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/21 02:08:06 by ybouryal          #+#    #+#             */
/*   Updated: 2026/01/04 02:00:22 by ybouryal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "game.h"
#include "render.h"

static int	window_init(t_game *game);
static int	image_init(t_game *game);
static int	load_textures(t_game *game, t_parser_data *p_data);

int	game_init(t_parser_data *p_data, t_game *game)
{
	if (!game || !p_data)
		return (GAME_ERR_PARAM);
	settings_init(&game->sett);
	if (arena_create(&game->arena, MAX_ARENA_SIZE, 0) != ARENA_OK)
		return (GAME_ERR_ARENA);
	if (map_init(game, p_data) != 0)
		return (GAME_ERR_MAP);
	if (player_init(game, p_data) != 0)
		return (GAME_ERR_PLAYER);
	game->floor_color = 0xFF000000 | p_data->flor.rgb;
	game->ceiling_color = 0xFF000000 | p_data->ceiling.rgb;
	game->screen = arena_alloc(&game->arena, sizeof(t_window));
	if (window_init(game) != 0)
		return (GAME_ERR_WINDOW);
	game->frame = arena_alloc(&game->arena, sizeof(t_image));
	if (image_init(game) != 0)
		return (GAME_ERR_IMAGE);
	if (load_textures(game, p_data) != 0)
		return (GAME_ERR_TEXTURE);
	if (set_hooks(game) != 0)
		return (GAME_ERR_HOOKS);
	window_renderer_register(game->screen, game_loop, game);
	return (GAME_OK);
}

static int	load_textures(t_game *game, t_parser_data *p_data)
{
	if (texture_load_xpm(game->screen, p_data->ea_tex.path, &game->texs[0])
		!= 0)
		return (GAME_ERR_TEXTURE);
	if (texture_load_xpm(game->screen, p_data->we_tex.path, &game->texs[1])
		!= 0)
		return (GAME_ERR_TEXTURE);
	if (texture_load_xpm(game->screen, p_data->so_tex.path, &game->texs[2])
		!= 0)
		return (GAME_ERR_TEXTURE);
	if (texture_load_xpm(game->screen, p_data->no_tex.path, &game->texs[3])
		!= 0)
		return (GAME_ERR_TEXTURE);
	return (0);
}

int	game_run(t_game *game)
{
	if (!game)
		return (GAME_ERR_PARAM);
	window_run(game->screen);
	return (GAME_OK);
}

static int	window_init(t_game *game)
{
	t_window	*w;

	if (!game)
		return (GAME_ERR_PARAM);
	w = game->screen;
	if (!w)
		return (GAME_ERR_PARAM);
	w->display = graphics_init();
	if (!w->display)
		return (GAME_ERR_WINDOW);
	w->height = game->sett.win_h;
	w->width = game->sett.win_w;
	w->title = CUB3D_WINDOW_TITLE;
	return (window_create(w));
}

int	image_init(t_game *game)
{
	t_window	*w;
	t_image		*img;

	if (!game)
		return (GAME_ERR_PARAM);
	w = game->screen;
	img = game->frame;
	if (!img || !w)
		return (GAME_ERR_PARAM);
	img->img = NULL;
	img->width = game->sett.win_w;
	img->height = game->sett.win_h;
	return (image_create(w, img));
}
