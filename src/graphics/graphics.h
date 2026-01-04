/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   graphics.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybouryal <ybouryal@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/24 14:21:45 by ybouryal          #+#    #+#             */
/*   Updated: 2025/08/24 16:14:28 by ybouryal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GRAPHICS_H
# define GRAPHICS_H

# include "graphics_types.h"
# include "window.h"
# include "image.h"
# include "texture.h"

void	*graphics_init(void);

void	graphics_destroy(void *display);

#endif /* GRAPHICS_H */
