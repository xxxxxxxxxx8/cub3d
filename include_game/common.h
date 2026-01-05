/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   common.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybouryal <ybouryal@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/24 11:31:29 by ybouryal          #+#    #+#             */
/*   Updated: 2026/01/04 15:42:04 by ybouryal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef COMMON_H
# define COMMON_H

# include "arena/arena.h"
# include "graphics/graphics.h"
# include "parser/parser.h"

# include <math.h>

# define PI 3.1415926535
# define EPSILON 1e10
# define MAX_ARENA_SIZE 25600 // (256 * 100) for alignement in arena
# define CUB3D_WINDOW_TITLE "*cub3d*"

typedef struct s_game	t_game;

enum
{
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

#endif /* COMMON_H */
