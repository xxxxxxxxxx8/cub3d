/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   game.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybouryal <ybouryal@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/21 01:59:59 by ybouryal          #+#    #+#             */
/*   Updated: 2025/09/21 11:27:52 by ybouryal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GAME_H
# define GAME_H

# include "map.h"
# include "player.h"
# include "graphics/graphics_types.h"
# include "arena/arena.h"

# define CUB3D_MAX_TEXTURES 4
# define CUB3D_WINDOW_HEIGHT 1080
# define CUB3D_WINDOW_WIDTH 1920
# define CUB3D_WINDOW_TITLE "*cub3d*"
# define CUB3D_GAME_MAX_ARENA_SIZE (256 * 100)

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

typedef struct s_game
{
	t_arena		*arena;
	t_window	*screen;
	t_image		*frame;
	t_map		*map;
	t_player	player;
	t_texture	texs[CUB3D_MAX_TEXTURES];
	int			*key_states;
}	t_game;

int	game_init(t_parser_data *p_data, t_game *game);

int	game_run(t_game *game);

#endif /* GAME_H */
