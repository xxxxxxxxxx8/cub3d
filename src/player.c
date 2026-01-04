/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybouryal <ybouryal@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/21 11:30:34 by ybouryal          #+#    #+#             */
/*   Updated: 2026/01/04 02:02:40 by ybouryal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "player.h"
#include "map.h"
#include "utils.h"
#include "game.h"

int	player_init(t_game *game, t_parser_data *p_data)
{
	t_player	*player;

	if (!game)
		return (GAME_ERR_PARAM);
	player = &game->player;
	if (!player)
		return (1);
	player->x = p_data->player.x * game->sett.tile_size;
	player->y = p_data->player.y * game->sett.tile_size;
	if (p_data->player.dir == 'N')
		player->angle = (3 * PI) / 2;
	else if (p_data->player.dir == 'E')
		player->angle = 0;
	else if (p_data->player.dir == 'S')
		player->angle = PI / 2;
	else if (p_data->player.dir == 'W')
		player->angle = PI;
	player->move_speed = game->sett.mov_speed;
	player->rot_speed = game->sett.rot_speed;
	return (0);
}

static void	calc_steps(t_game *game, double *mov, double delta_time)
{
	t_player	*p;

	p = &game->player;
	mov[0] = 0;
	mov[1] = 0;
	mov[2] = 0;
	p = &game->player;
	if (game->keys.forward)
		mov[0] += p->move_speed * delta_time;
	if (game->keys.backward)
		mov[0] -= p->move_speed * delta_time;
	if (game->keys.strafe_left)
		mov[1] -= p->move_speed * delta_time;
	if (game->keys.strafe_right)
		mov[1] += p->move_speed * delta_time;
	if (game->keys.turn_left)
		mov[2] -= p->rot_speed * delta_time;
	if (game->keys.turn_right)
		mov[2] += p->rot_speed * delta_time;
}

void	player_update(t_game *game, double delta_time)
{
	t_player	*p;
	double		mov[3];
	double		delta[2];

	if (!game)
		return ;
	p = &game->player;
	calc_steps(game, mov, delta_time / 1000.0);
	p->angle = normalize_angle(p->angle + mov[2]);
	delta[0] = cos(p->angle) * mov[0] - sin(p->angle) * mov[1];
	delta[1] = sin(p->angle) * mov[0] + cos(p->angle) * mov[1];
	if (!map_wall_at(game, p->x + delta[0], p->y) && !map_wall_at(game, p->x, p->y + delta[1]))
	{
		p->x += delta[0];
		p->y += delta[1];
	}
	// 	p->x += delta[0];
	// if (!map_wall_at(game, p->x, p->y + delta[1]))
	// 	p->y += delta[1];
}
