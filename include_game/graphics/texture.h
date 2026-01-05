/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   texture.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybouryal <ybouryal@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/20 22:56:27 by ybouryal          #+#    #+#             */
/*   Updated: 2026/01/04 02:23:58 by ybouryal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef TEXTURE_H
# define TEXTURE_H

# include "image.h"
# include "graphics_types.h"
# include "../arena/arena.h"

int		texture_load_xpm(t_window *win, const char *path, t_texture *tex);

void	texture_destroy(t_window *win, t_texture *tex);

int		texture_get_pixel(t_texture *tex, int x, int y);

#endif /* TEXTURE_H */
