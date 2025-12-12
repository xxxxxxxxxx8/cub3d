/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_args.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 0xC1ph3rX <marvin@42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/08 15:44:46 by 0xC1ph3rX         #+#    #+#             */
/*   Updated: 2025/12/08 15:45:05 by 0xC1ph3rX        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"
void check_args(char *argv[], int argc)
{
	int fd;
	int len;

	if (argc != 2)
		ft_error("Invalid number of arguments");
	len = ft_strlen(argv[1]);
	if (len < 5 || ft_strncmp(argv[1] + len - 4, ".cub", 4) != 0)
		ft_error("File extension must be .cub");
	fd = open(argv[1], O_RDONLY);
	if (fd < 0)
		ft_error("Cannot open file");
	close(fd);
}

void ft_error(char *msg)
{
	if (msg && *msg)
	{
		write(1,"Error\n",6);
		write(1,msg,ft_strlen(msg));
		write(1,"\n",1);
	}
	else
		write(1,"Error\n",6);
	exit(1); 
}

void init_data(t_parser_data *data)
{
	ft_memset(data, 0, sizeof(t_parser_data));
    data->flor.r = -1;
    data->ceiling.r = -1;
    data->map = NULL;
    data->map_height = 0;
	data->map_width = 0;
	if (arena_create(&data->arena, 1024 * 1024, ARENA_DEFAULT_ALIGNMENT) != ARENA_OK)
		ft_error("Arena initialization failed");
	data->map_lines = NULL;
}

char *ws_sk(char *str)
{
	while (*str && (*str == ' ' || *str == '\n' || *str == '\t' ))
		str++;
	return (str); }
