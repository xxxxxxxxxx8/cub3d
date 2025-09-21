// TODO: add 42 header
// TODO: fix norminette
#include "parser.h"

void check_required_elements(t_parser_data *data)
{
    if (!data->no_tex.path) ft_error("Missing NO texture");
    if (!data->so_tex.path) ft_error("Missing SO texture");
    if (!data->we_tex.path) ft_error("Missing WE texture");
    if (!data->ea_tex.path) ft_error("Missing EA texture");
    if (data->flor->r == -1) ft_error("Missing floor color");
    if (data->ceiling->r == -1) ft_error("Missing ceiling color");
}

void rp_check_wall_2(t_parser_data *data)
{
    int i;
    int len;
    i = 0;

    while(i < data->map_height)
    {
        len = ft_strlen(data->map[i]);
       
        if(data->map[i][0] != ' ' && data->map[i][0] != '1')
            ft_error("Map must be surrounded by walls");
        
        if(data->map[i][len - 1] != ' ' && data->map[i][len - 1] != '1')
            ft_error("Map must be surrounded by walls");
        
        i++; 
    }
}

void rp_check_wall_1(t_parser_data *data)
{
    int i;
    
    i = 0;
    while(data->map[0][i])
    {
        if(data->map[0][i] != '1' && data->map[0][i] != ' ')
            ft_error("Map must be surrounded by walls");
        i++;
    }
    
    i = 0;
    while(data->map[data->map_height - 1][i])
    {
        if(data->map[data->map_height - 1][i] != '1' && data->map[data->map_height - 1][i] != ' ')
            ft_error("Map must be surrounded by walls");
        i++;
    }
    rp_check_wall_2(data);
}


		
		

void rp_check_characters(t_parser_data *data)
{
	int i;
	int j;
	char c;

	i = 0;
	while (i < data->map_height)
	{
		j = 0;
		while (data->map[i][j])
		{
			c = data->map[i][j];
			if (c != '0' && c != '1' && c != 'N' && c != 'S' && 
				c != 'E' && c != 'W' && c != ' ')
				ft_error("Invalid character in map");
			j++;
		}
		i++;
	}
}

void set_position(t_parser_data *data, int *pos_player)
{
	int i;
	int j;

	i = 0;
	while (i < data->map_height)
	{
		j = 0;
		while (data->map[i][j])
		{
			if (data->map[i][j] == 'N' || data->map[i][j] == 'S' ||
				data->map[i][j] == 'E' || data->map[i][j] == 'W')
			{
				(*pos_player)++;
				data->player->x = j;
				data->player->y = i;
			}
			j++;
		}
		i++;
	}
}


void rp_vertical_spaces(t_parser_data *data, int i, int j, int len) 
{
	if(data->map[i][j] == '0' || data->map[i][j] == 'N' || 
		data->map[i][j] == 'S' || data->map[i][j] == 'E' || 
		data->map[i][j] == 'W')
	{
		if(j + 1 < len && data->map[i][j + 1] == ' ')
			ft_error("Map not complete: walkable space adjacent to empty space");
		if(j > 0 && data->map[i][j - 1] == ' ')
			ft_error("Map not complete: walkable space adjacent to empty space");
	}
}

void rp_horizontal_spaces(t_parser_data *data, int i, int j)
{
	int  above;
	int below;
	if(data->map[i][j] == '0' || data->map[i][j] == 'N' || 
		data->map[i][j] == 'S' || data->map[i][j] == 'E' || 
		data->map[i][j] == 'W')
	{
		if(i > 0)
		{
			above = ft_strlen(data->map[i - 1]);
			if(j >= above || data->map[i - 1][j] == ' ')
				ft_error("Map not complete: walkable space adjacent to empty space");
		}
		if(i + 1 < data->map_height)
		{
			below = ft_strlen(data->map[i + 1]);
			if(j >= below || data->map[i + 1][j] == ' ')
				ft_error("Map not complete: walkable space adjacent to empty space");
		}

	}
}

void rp_check_spaces(t_parser_data *data)
{
	int i;
	int j;
	int len;
	i = 0;
	while( i < data->map_height)
	{
		j = 0;
		len = ft_strlen(data->map[i]);
		while( j < len)
		{
			rp_horizontal_spaces(data, i, j);
			rp_vertical_spaces(data, i, j,len);
			j++	;
		}
		i++;
	}
}
void rp_valid_map(t_parser_data *data)
{
	int pos_player;

	pos_player = 0;
	if (!data->map || !data->map_height)
		ft_error("No map found");
	rp_check_characters(data);
	set_position(data, &pos_player);
	if (pos_player != 1)
		ft_error("Map must have exactly one player");
	
	rp_check_spaces(data);
	rp_check_wall_1(data);
}
