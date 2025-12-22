/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybouryal <ybouryal@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/21 11:30:34 by ybouryal          #+#    #+#             */
/*   Updated: 2025/09/21 11:32:10 by ybouryal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "player.h"
#include "map.h"
#include "utils.h"

int	player_init(t_parser_data *p_data, t_player *player)
{
	assert(player != NULL);
	player->x = p_data->player.x * CUB3D_TILE_SIZE;
	player->y = p_data->player.y * CUB3D_TILE_SIZE;
	if (p_data->player.dir == 'N')
		player->angle = 3 * PI / 2;			// facing up
	else if (p_data->player.dir == 'E')
		player->angle = 0;					// facing right
	else if (p_data->player.dir == 'S')
		player->angle = PI / 2;				// facing down
	else if (p_data->player.dir == 'W')
		player->angle = PI;					// facing left
	player->move_speed = 150;
	player->rot_speed = 90 * (PI / 180);
	return (0);
}

void	player_update(t_game *game, double delta_time)
{
	t_player	*p;
	double		rot_step;
	double		mov_step;
	double		strafe_step;
	double		dx, dy;

	rot_step = 0;
	mov_step = 0;
	strafe_step = 0;
	delta_time /= 1000.0;
	p = &game->player;
	if (game->keys.forward)
		mov_step += p->move_speed * delta_time;
	if (game->keys.backward)
		mov_step -= p->move_speed * delta_time;
	if (game->keys.strafe_left)
		strafe_step -= p->move_speed * delta_time;
	if (game->keys.strafe_right)
		strafe_step += p->move_speed * delta_time;
	if (game->keys.turn_left)
		rot_step -= p->rot_speed * delta_time;
	if (game->keys.turn_right)
		rot_step += p->rot_speed * delta_time;

	p->angle = normalize_angle(p->angle + rot_step);
	dx = cos(p->angle) * mov_step - sin(p->angle) * strafe_step;
	dy = sin(p->angle) * mov_step + cos(p->angle) * strafe_step;

    // double length = sqrt(dx*dx + dy*dy);
    // if (length > p->move_speed * delta_time)
    // {
    //     double scale = (p->move_speed * delta_time) / length;
    //     dx *= scale;
    //     dy *= scale;
    // }
	if (!map_wall_at(&game->map, p->x + dx, p->y))
		p->x += dx;
	if (!map_wall_at(&game->map, p->x, p->y + dy))
		p->y += dy;
}
