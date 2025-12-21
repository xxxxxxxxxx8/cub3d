/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   window.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybouryal <ybouryal@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/24 15:39:38 by ybouryal          #+#    #+#             */
/*   Updated: 2025/09/21 11:08:46 by ybouryal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "window.h"

#define ON_EXPOSE	12
#define	ON_DESTROY	17
#define ON_KEYDOWN	2
#define ON_KEYUP	3

int	window_create(t_window *w)
{
	if (!w)
		return (-1);
	w->window = mlx_new_window(w->display, w->width, w->height, w->title);
	if (!w->window)
		return (-1);
	return (0);
}

void	window_destroy(t_window *w)
{
	if (!w || !w->window)
		return ;
	mlx_destroy_window(w->display, w->window);
}

int	window_display_image(t_window *window, const t_image *image)
{
	if (!window || !image)
		return (-1);
	mlx_put_image_to_window(window->display, window->window, image->img, 0, 0);
	return (0);
}

int	window_clear_image(t_window *window)
{
	if (!window)
		return (-1);
	mlx_clear_window(window->display, window->window);
	return (0);
}

void	window_set_event_handlers(t_window *w, const t_event_handlers *handlers)
{
	if (handlers->on_expose)
		mlx_hook(w->window, ON_EXPOSE, (1L << 15), handlers->on_expose, handlers->user_data);
	if (handlers->on_destroy)
		mlx_hook(w->window, ON_DESTROY, 0, handlers->on_destroy, handlers->user_data);
	if (handlers->on_key_press)
		mlx_hook(w->window, ON_KEYDOWN, 1L, handlers->on_key_press, handlers->user_data);
	if (handlers->on_key_release)
		mlx_hook(w->window, ON_KEYUP, (1L << 1), handlers->on_key_release, handlers->user_data);
}

void	window_renderer_register(t_window *w, int (*renderer)(void *data), void *user_data)
{
	mlx_loop_hook(w->display, renderer, user_data);
}

void	window_run(t_window *w)
{
	mlx_loop(w->display);
}

void	window_stop(t_window *w)
{
	mlx_loop_end(w->display);
}
