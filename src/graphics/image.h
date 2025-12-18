/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   image.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybouryal <ybouryal@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/24 14:22:57 by ybouryal          #+#    #+#             */
/*   Updated: 2025/09/20 23:35:48 by ybouryal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef IMAGE_H
# define IMAGE_H

# include "graphics_types.h"
# define CUB3D_TILE_SIZE 32

int		image_create(t_window *w, t_image *img);

void	image_destroy(t_window *w, t_image *img);

void	image_clear(t_image *image, int color);

void	image_draw_pixel(t_image *img, int x, int y, int color);

void	image_draw_tile(t_image *img, int x, int y, int color);

void	image_draw_vline(t_image *img, int x, int y[2], int color);

void	image_draw_line(t_image *img, int x[2], int y[2], int color);

#endif /* IMAGE_H */
