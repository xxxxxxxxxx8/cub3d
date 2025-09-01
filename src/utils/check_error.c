
#include "../cub3d.h"
#include <stdio.h>
#include <stdlib.h>


void ft_check(int argc, char *argv[])
{
	int len;
	char *filename;
	if (argc != 2)
	{
		printf("Error\nHey! You need to provide exactly one map file.\nUsage: ./cub3d <map.cub>\n");
		exit(EXIT_SUCCESS);
	}
	filename = argv[1];
	len = ft_strlen(filename);
	if (len < 5 || ft_strncmp(&filename[len - 4], ".cub", 4) != 0 || filename[len - 5] != '.') 
	{
		printf("Error\nHmm, that filename is too short. Please use a valid .cub map file.\n");
		exit(EXIT_SUCCESS);
	}
	
}