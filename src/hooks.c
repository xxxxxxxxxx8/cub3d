/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hooks.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybouryal <ybouryal@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/21 10:56:27 by ybouryal          #+#    #+#             */
/*   Updated: 2025/09/21 11:27:12 by ybouryal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "hooks.h"

void	cleanup(t_game *game);

int	on_key_press(int key, void *data)
{
	printf("I'm giggled\n");
	if (key == KEY_ESCAPE || key == KEY_Q)
		return (on_destroy(data));
	return (0);
}

int	on_key_release(int key, void *data)
{
	if (key == KEY_ESCAPE || key == KEY_Q)
		return (on_destroy(data));
	return (0);
}

int	on_destroy(void *data)
{
	// cleanup(data);
	// exit(0);
	window_stop(((t_game *)data)->screen);
	return (0);
}

int	on_expose(void *data)
{
	render_frame(data);
	return (0);
}

int	set_hooks(t_game *game)
{
	t_event_handlers h;

	h.on_destroy = on_destroy;
	h.on_expose = on_expose;
	h.on_key_press = on_key_press;
	h.on_key_release = on_key_release;
	h.user_data = game;
	window_set_event_handlers(game->screen, &h);
	return (0);
}
