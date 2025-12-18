/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   game.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybouryal <ybouryal@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/21 01:59:59 by ybouryal          #+#    #+#             */
/*   Updated: 2025/12/18 16:08:50 by ybouryal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GAME_H
# define GAME_H

# include "map.h"
# include "player.h"
# include "common.h"
# include "graphics/window.h"
# include "graphics/image.h"
# include "graphics/graphics.h"
# include "graphics/texture.h"
# include "parser/parser.h"
# include "ray.h"

int	game_init(t_parser_data *p_data, t_game *game);

int	game_run(t_game *game);

#endif /* GAME_H */
