/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   game.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybouryal <ybouryal@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/21 01:59:59 by ybouryal          #+#    #+#             */
/*   Updated: 2026/01/04 02:25:30 by ybouryal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GAME_H
# define GAME_H

# include "common.h"
# include "map.h"
# include "ray.h"
# include "hooks.h"
# include "player.h"
# include "settings.h"

typedef struct s_game	t_game;

struct s_game
{
	t_arena		arena;
	t_window	*screen;
	t_image		*frame;
	t_map		map;
	t_player	player;
	t_texture	texs[CUB3D_MAX_TEXTURES];
	int			floor_color;
	int			ceiling_color;
	t_ray		rays[CUB3D_MAX_RAYS];
	t_settings	sett;
	t_input		keys;
};

int	game_init(t_parser_data *p_data, t_game *game);

int	game_run(t_game *game);

#endif /* GAME_H */
