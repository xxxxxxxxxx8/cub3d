/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybouryal <ybouryal@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/21 01:58:25 by ybouryal          #+#    #+#             */
/*   Updated: 2026/01/04 01:58:09 by ybouryal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PLAYER_H
# define PLAYER_H

# include "common.h"

typedef struct s_player
{
	double	x;
	double	y;
	double	angle;
	double	move_speed;
	double	rot_speed;
}	t_player;

int		player_init(t_game *game, t_parser_data *p_data);

void	player_update(t_game *game, double delta_time);

#endif /* PLAYER_H */
