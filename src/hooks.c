/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hooks.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybouryal <ybouryal@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/21 10:56:27 by ybouryal          #+#    #+#             */
/*   Updated: 2025/12/18 16:21:47 by ybouryal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "hooks.h"
#include "render.h"
#include "game.h"

int	on_key_press(int key, void *data)
{
	t_game	*game;

	game = (t_game *)data;
	if (key == KEY_ESCAPE || key == KEY_Q)
		game->keys.exit = 1;
	else if (key == KEY_A || key == KEY_H)
		game->keys.strafe_left = 1;
	else if (key == KEY_S || key == KEY_DOWN || key == KEY_J)
		game->keys.backward = 1;
	else if (key == KEY_W || key == KEY_UP || key == KEY_K)
		game->keys.forward = 1;
	else if (key == KEY_D || key == KEY_L)
		game->keys.strafe_right = 1;
	else if (key == KEY_LEFT)
		game->keys.turn_left = 1;
	else if (key == KEY_RIGHT)
		game->keys.turn_right = 1;
	return (0);
}

int	on_key_release(int key, void *data)
{
	t_game	*game;

	game = (t_game *)data;
	if (key == KEY_ESCAPE || key == KEY_Q)
		game->keys.exit = 1;
	else if (key == KEY_A || key == KEY_H)
		game->keys.strafe_left = 0;
	else if (key == KEY_S || key == KEY_DOWN || key == KEY_J)
		game->keys.backward = 0;
	else if (key == KEY_W || key == KEY_UP || key == KEY_K)
		game->keys.forward = 0;
	else if (key == KEY_D || key == KEY_L)
		game->keys.strafe_right = 0;
	else if (key == KEY_LEFT)
		game->keys.turn_left = 0;
	else if (key == KEY_RIGHT)
		game->keys.turn_right = 0;
	return (0);
}

int	on_destroy(void *data)
{
	t_game	*game;

	game = (t_game *)data;
	game->keys.exit = 1;
	return (0);
}

int	on_expose(void *data)
{
	game_loop(data);
	return (0);
}

int	set_hooks(t_game *game)
{
	t_event_handlers	h;

	h.on_destroy = on_destroy;
	h.on_expose = on_expose;
	h.on_key_press = on_key_press;
	h.on_key_release = on_key_release;
	h.user_data = game;
	window_set_event_handlers(game->screen, &h);
	return (0);
}
