/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   image.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybouryal <ybouryal@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/24 16:04:55 by ybouryal          #+#    #+#             */
/*   Updated: 2026/01/04 02:20:52 by ybouryal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "image.h"

int	image_create(t_window *w, t_image *img)
{
	if (!img || !w)
		return (-1);
	img->img = mlx_new_image(w->display, img->width, img->height);
	if (!img->img)
		return (-1);
	img->addr = mlx_get_data_addr(img->img,
			&img->bpp,
			&img->line_length,
			&img->endian);
	return (0);
}

void	image_destroy(t_window *w, t_image *img)
{
	if (!w || !img || !img->img)
		return ;
	mlx_destroy_image(w->display, img->img);
	img->img = (void *)0;
}

void	image_clear(t_image *img, int color)
{
	int	i;
	int	j;

	if (!img)
		return ;
	j = 0;
	while (j < img->height)
	{
		i = 0;
		while (i < img->width)
		{
			image_draw_pixel(img, i, j, color);
			i++;
		}
		j++;
	}
}

void	image_draw_pixel(t_image *img, int x, int y, int color)
{
	char	*dst;

	if (!img)
		return ;
	if (x >= 0 && x < img->width && y >= 0 && y < img->height)
	{
		dst = img->addr + (y * img->line_length + x * (img->bpp / 8));
		*(unsigned int *)dst = color;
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
