/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   graphics.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybouryal <ybouryal@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/24 15:37:30 by ybouryal          #+#    #+#             */
/*   Updated: 2025/08/24 15:39:07 by ybouryal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "graphics.h"
#include <assert.h>
#include <stdlib.h>

void	*graphics_init(void)
{
	void	*display;

	display = mlx_init();
	return (display);
}

void	graphics_destroy(void *display)
{
	// if (!display)
	// 	return ;
	assert(display);
	mlx_destroy_display(display);
	free(display);
}
