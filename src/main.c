/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybouryal <ybouryal@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/17 22:04:09 by ybouryal          #+#    #+#             */
/*   Updated: 2025/09/21 11:29:33 by ybouryal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "arena/arena.h"
#include "cub3d.h"
#include "parser/parser.h"
#include "game.h"

void	cleanup(t_game *game);

int	main(int ac, char **av)
{
	t_parser_data	p_data;
	t_game			game;

	ft_memset(&game, 0, sizeof(t_game));
	ft_memset(&p_data, 0, sizeof(t_parser_data));
	parse(ac, av, &p_data);
	if (game_init(&p_data, &game) != GAME_OK)
		return (cleanup(&game), 1);
	game_run(&game);
	cleanup(&game);
	arena_destroy(&p_data.arena);
	return (0);
}

void	cleanup(t_game *game)
{
	int	i;

	// if (!game)
	// 	return ;
	assert(game);
	image_destroy(game->screen, game->frame);
	i = 0;
	while (i < 4)
	{
		texture_destroy(game->screen, &game->texs[i]);
		i++;
	}
	window_destroy(game->screen);
	graphics_destroy(game->screen->display);
	arena_destroy(&game->arena);
}
