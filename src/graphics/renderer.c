/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybouryal <ybouryal@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/04 15:26:40 by ybouryal          #+#    #+#             */
/*   Updated: 2026/01/04 15:27:13 by ybouryal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "window.h"

void	window_renderer_register(
			t_window *w,
			int (*renderer)(void *data),
			void *user_data
)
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
