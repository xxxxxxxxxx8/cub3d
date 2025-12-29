/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   image.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybouryal <ybouryal@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/24 16:04:55 by ybouryal          #+#    #+#             */
/*   Updated: 2025/09/21 10:42:30 by ybouryal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "image.h"
#include <assert.h>
#include <stdlib.h>

int		image_create(t_window *w, t_image *img)
{
	if (!img || !w)
		return (-1);
	img->img = mlx_new_image(w->display, img->width, img->height);
	if (!img->img)
		return (-1);
	img->addr = mlx_get_data_addr(img->img, &img->bpp, &img->line_length, &img->endian);
	return (0);
}

void	image_destroy(t_window *w, t_image *img)
{
	assert(w != NULL);
	assert(img != NULL);
	assert(img->img != NULL);
	// if (!w || !img)
	// 	return ;
	mlx_destroy_image(w->display, img->img);
	img->img = (void *)0;
}

void	image_clear(t_image *img, int color)
{
	int	i;
	int	j;

	j = 0;
	while (j < img->height)
	{
		i = 0;
		while (i < img->width) {
			image_draw_pixel(img, i, j, color);
			i++;
		}
		j++;
	}
}

void	image_draw_pixel(t_image *img, int x, int y, int color)
{
	char	*dst;

	if (x >= 0 && x < img->width && y >= 0 && y < img->height)
	{
		dst = img->addr + (y * img->line_length + x * (img->bpp / 8));
		*(unsigned int *)dst = color;
	}
}

// temporary functions
void	image_draw_tile(t_image *img, int x, int y, int color)
{
	int	i;
	int	j;

	i = 0;
	while (i < CUB3D_TILE_SIZE)
	{
		j = 0;
		while (j < CUB3D_TILE_SIZE)
		{
			image_draw_pixel(img, x + i, y + j, color);
			j++;
		}
		i++;
	}
}

void	image_draw_vline(t_image *img, int x, int y[2], int color)
{
	int	j;

	j = y[0];
	while (j < y[1])
	{
		image_draw_pixel(img, x, j, color);
		j++;
	}
}

void	image_draw_line(t_image *img, int x[2], int y[2], int color)
{
	int	x0 = x[0];
	int	x1 = x[1];
	int	y0 = y[0];
	int	y1 = y[1];
    int dx = abs(x1 - x0);
    int dy = abs(y1 - y0);

    int sx = (x0 < x1) ? 1 : -1;
    int sy = (y0 < y1) ? 1 : -1;

    int err = dx - dy;

    while (1)
    {
        image_draw_pixel(img, x0, y0, color);

        if (x0 == x1 && y0 == y1)
            break;

        int e2 = 2 * err;

        if (e2 > -dy)
        {
            err -= dy;
            x0 += sx;
        }

        if (e2 < dx)
        {
            err += dx;
            y0 += sy;
        }
    }
}
