/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   window.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybouryal <ybouryal@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/24 14:22:11 by ybouryal          #+#    #+#             */
/*   Updated: 2026/01/04 02:23:20 by ybouryal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef WINDOW_H
#define WINDOW_H

# define ON_EXPOSE	12
# define	ON_DESTROY	17
# define ON_KEYDOWN	2
# define ON_KEYUP	3

#include "graphics_types.h"

int window_create(t_window *w);
void window_destroy(t_window *w);

int window_display_image(t_window *w, const t_image *image);
int window_clear_image(t_window *window);
void window_set_event_handlers(t_window *w, const t_event_handlers *handlers);

void window_renderer_register(t_window *w, int (*renderer)(void *data),
                              void *user_data);
void window_run(t_window *w);
void window_stop(t_window *w);

#endif /* WINDOW_H */
