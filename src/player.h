/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybouryal <ybouryal@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/21 01:58:25 by ybouryal          #+#    #+#             */
/*   Updated: 2025/12/18 16:18:50 by ybouryal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PLAYER_H
# define PLAYER_H

# include "parser/parser.h"
# include <assert.h>
# include "graphics/image.h"

int	player_init(t_parser_data *p_data, t_player *player);

#endif /* PLAYER_H */
