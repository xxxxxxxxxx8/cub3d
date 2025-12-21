/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybouryal <ybouryal@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/21 01:58:25 by ybouryal          #+#    #+#             */
/*   Updated: 2025/12/18 16:18:50 by ybouryal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PLAYER_H
#define PLAYER_H

#include "graphics/image.h"
#include "parser/parser.h"
#include <assert.h>

int player_init(t_parser_data *p_data, t_player *player);

void player_update(t_game *game, double delta_time);

#endif /* PLAYER_H */
