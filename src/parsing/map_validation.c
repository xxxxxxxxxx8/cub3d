#include "../headers/cub3.h"

void check_required_elements(s_parser_data *data)
{
    if (!data->no_tex.path) ft_error("Missing NO texture");
    if (!data->so_tex.path) ft_error("Missing SO texture");
    if (!data->we_tex.path) ft_error("Missing WE texture");
    if (!data->ea_tex.path) ft_error("Missing EA texture");
    if (data->flor->r == -1) ft_error("Missing floor color");
    if (data->ceiling->r == -1) ft_error("Missing ceiling color");
}

void rp_check_wall_2(s_parser_data *data)
{
    int i;
    int len;
    i = 0;

    while(i < data->map_height)
    {
        len = ft_strlen(data->map[i]);
        if(len == 0)
        {
            i++;
            continue;
        }
        
        if(data->map[i][0] != ' ' && data->map[i][0] != '1')
            ft_error("Map must be surrounded by walls");
        
        if(data->map[i][len - 1] != ' ' && data->map[i][len - 1] != '1')
            ft_error("Map must be surrounded by walls");
        
        i++; 
    }
}

void rp_check_wall_1(s_parser_data *data)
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

void check_map_enclosure(s_parser_data *data)
{
    int i, j;
    
    for (i = 0; i < data->map_height; i++)
    {
        for (j = 0; data->map[i][j]; j++)
        {
            if (data->map[i][j] == '0' || data->map[i][j] == 'N' || 
                data->map[i][j] == 'S' || data->map[i][j] == 'E' || 
                data->map[i][j] == 'W')
            {
                if (i == 0 || i == data->map_height - 1)
                    ft_error("Map not properly enclosed - walkable space at edge");
                
                if (j == 0 || data->map[i][j - 1] == ' ')
                    ft_error("Map not properly enclosed - walkable space next to void");
                
                if (j == (int)ft_strlen(data->map[i]) - 1 || data->map[i][j + 1] == ' ')
                    ft_error("Map not properly enclosed - walkable space next to void");
                
                if (i > 0 && j < (int)ft_strlen(data->map[i - 1]) && data->map[i - 1][j] == ' ')
                    ft_error("Map not properly enclosed - walkable space next to void");
                
                if (i < data->map_height - 1 && j < (int)ft_strlen(data->map[i + 1]) && data->map[i + 1][j] == ' ')
                    ft_error("Map not properly enclosed - walkable space next to void");
                
                if (i > 0 && j >= (int)ft_strlen(data->map[i - 1]))
                    ft_error("Map not properly enclosed - walkable space next to void");
                
                if (i < data->map_height - 1 && j >= (int)ft_strlen(data->map[i + 1]))
                    ft_error("Map not properly enclosed - walkable space next to void");
            }
        }
    }
}

void check_valid_characters(s_parser_data *data)
{
    int i, j;
    
    for (i = 0; i < data->map_height; i++)
    {
        for (j = 0; data->map[i][j]; j++)
        {
            char c = data->map[i][j];
            if (c != '0' && c != '1' && c != 'N' && c != 'S' && 
                c != 'E' && c != 'W' && c != ' ')
                ft_error("Invalid character in map");
        }
    }
}

void rp_valid_map(s_parser_data *data)
{
    int pos_player = 0;
    int i, j;
    char player_dir = '\0';
    
    if (!data->map || !data->map_height)
        ft_error("No map found");
    
    check_valid_characters(data);
    
    for (i = 0; i < data->map_height; i++)
    {
        for (j = 0; data->map[i][j]; j++)
        {
            if (data->map[i][j] == 'N' || data->map[i][j] == 'S' ||
                data->map[i][j] == 'E' || data->map[i][j] == 'W')
            {
                pos_player++;
                data->player->x = j;
                data->player->y = i;
                player_dir = data->map[i][j];
            }
        }
    }
    
    if (pos_player != 1)
        ft_error("Map must have exactly one player");
    
    check_map_enclosure(data);
    rp_check_wall_1(data);
    
}
