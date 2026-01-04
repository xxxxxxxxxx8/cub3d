/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   texture.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybouryal <ybouryal@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/20 23:38:12 by ybouryal          #+#    #+#             */
/*   Updated: 2026/01/04 02:22:40 by ybouryal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "texture.h"
#include "graphics_types.h"

int	texture_get_pixel(t_texture *tex, int x, int y)
{
	int		color;
	char	*dst;

	color = 0;
	if (!tex)
		return (1);
	if (x >= 0 && x < tex->img.width && y >= 0 && y < tex->img.height)
	{
		dst = tex->img.addr + (y * tex->img.line_length + x * tex->img.bpp / 8);
		color = *(unsigned int*)dst;
	}
	return (color);
}

void	texture_destroy(t_window *win, t_texture *tex)
{
	if (!win || !tex || !tex->img.img)
		return ;
	image_destroy(win, &tex->img);
}

int	texture_load_xpm(t_window *win, const char *path, t_texture *tex)
{
	if (!win || !tex || !path)
		return (1);
	tex->img.img = mlx_xpm_file_to_image(win->display, (char *)path,
									&tex->img.width, &tex->img.height);
	if (!tex->img.img)
		return (1);
	tex->img.addr = mlx_get_data_addr(tex->img.img, &tex->img.bpp,
									&tex->img.line_length, &tex->img.endian);
	tex->width = tex->img.width;
	tex->height = tex->img.height;
	return (0);
}
