#include "../headers/cub3.h"

void check_xpm(char *line)
{
    int len;
    int fd;
    len = ft_strlen(line);
    if(len > 0 && line[len -1] == '\n')
    {
        line[len - 1] = '\0';
        len--;
    }
    if (len < 4 || ft_strncmp(line + len - 4, ".xpm", 4) != 0)
        ft_error("Texture must be .xpm");
    fd = open(line, O_RDONLY);
    if (fd < 0)
        ft_error("Cannot open texture file");
    close(fd);
}

int is_map(char *line)
{
    char *p;
    p = ws_sk(line);
    if (*p == '\0') return 0;
    while (*p && *p != '\n')
    {
        if (*p != '0' && *p != '1' && *p != 'N' && *p != 'S'
            && *p != 'E' && *p != 'W' && *p != ' ')
            return 0;
        p++;
    }
    return 1;
}

void rp_get_config(char *file, s_parser_data *data)
{
    int fd = open(file, O_RDONLY);
    char *line;
    int map_started = 0;
    int count = 0;
    
    if(fd < 0)
        ft_error("Cannot open file");
        
    while((line = get_next_line(fd)))
    {
        if(*line == '\n')
        {
            if(map_started && count > 0)
            {
                cpy_map("", data, &count);
            }
            free(line);
            continue;
        }
        
        if(!map_started)
        {
            if(texter(line, data) || color(line, data))
            {
                free(line);
                continue;
            }
            else if(is_map(line))
            {
                map_started = 1;
                cpy_map(line, data, &count);
                free(line);
                continue;
            }
            else
            {
                ft_error("Invalid line in file");
            }
        }
        else
        {
            if(is_map(line))
            {
                cpy_map(line, data, &count);
            }
            else
            {
                ft_error("Invalid character in map");
            }
        }
        free(line);
    }
    
    close(fd);
    data->map_height = count;
    
    if(count == 0)
        ft_error("No map found in file");
}

void cpy_map(char *line, s_parser_data *data, int *count)
{
    int len;
    len = ft_strlen(line);
    if(len > 0 && line[len - 1] == '\n')
        line[len - 1] = '\0';
    
    data->map = realloc(data->map, sizeof(char *) * (*count + 1));
    if(!data->map)
        ft_error("Memory allocation failed");
    data->map[*count] = ft_strdup(line);
    if(!data->map[*count])
        ft_error("Memory allocation failed");
    (*count)++;
}

