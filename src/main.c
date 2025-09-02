#include "cub3.h"
#include <fcntl.h>
#include <stdlib.h>
#include <unistd.h>

void ft_error(char *msg)
{
    if (msg)
        ft_printf("Error: %s\n", msg);
    else
        ft_printf("Error\n");
    exit(1);
}

void check_args(int argc, char *argv[])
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

void init_data(s_parser_data *data)
{
    ft_memset(data, 0, sizeof(s_parser_data));
    data->flor = malloc(sizeof(s_color));
    data->ceiling = malloc(sizeof(s_color));
    if (!data->flor || !data->ceiling)
        ft_error("Memory allocation failed");

    data->flor->r = -1;
    data->ceiling->r = -1;
}

char *skip_ws(char *line)
{
    while (*line && (*line == ' ' || *line == '\t'))
        line++;
    return (line);
}

void check_path_xpm(char *path)
{
    int len = ft_strlen(path);
    int fd;

    if (len < 4 || ft_strncmp(path + len - 4, ".xpm", 4) != 0)
        ft_error("Texture must be .xpm");
    fd = open(path, O_RDONLY);
    if (fd < 0)
        ft_error("Cannot open texture file");
    close(fd);
}

int path_texter(char *line, s_parser_data *data)
{
    char *p = skip_ws(line);

    if (ft_strncmp(p, "NO ", 3) == 0)
    {
        p += 3;
        p = skip_ws(p);
        check_path_xpm(p);
        if (data->no_tex.path) ft_error("Duplicate NO");
        data->no_tex.path = ft_strdup(p);
        return (1);
    }
    if (ft_strncmp(p, "SO ", 3) == 0)
    {
        p += 3;
        p = skip_ws(p);
        check_path_xpm(p);
        if (data->so_tex.path) ft_error("Duplicate SO");
        data->so_tex.path = ft_strdup(p);
        return (1);
    }
    if (ft_strncmp(p, "WE ", 3) == 0)
    {
        p += 3;
        p = skip_ws(p);
        check_path_xpm(p);
        if (data->we_tex.path) ft_error("Duplicate WE");
        data->we_tex.path = ft_strdup(p);
        return (1);
    }
    if (ft_strncmp(p, "EA ", 3) == 0)
    {
        p += 3;
        p = skip_ws(p);
        check_path_xpm(p);
        if (data->ea_tex.path) ft_error("Duplicate EA");
        data->ea_tex.path = ft_strdup(p);
        return (1);
    }
    return (0);
}

int path_color(char *line, s_parser_data *data)
{
    char *p = skip_ws(line);
    int r, g, b;

    if (*p != 'F' && *p != 'C')
        return (0);
    char type = *p;
    p += 1;
    p = skip_ws(p);

    r = ft_atoi(p);
    while (*p && *p != ',') p++;
    if (*p == ',') p++;
    g = ft_atoi(p);
    while (*p && *p != ',') p++;
    if (*p == ',') p++;
    b = ft_atoi(p);

    if (r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255)
        ft_error("RGB must be 0-255");

    if (type == 'F')
    {
        if (data->flor->r != -1) ft_error("Duplicate floor color");
        data->flor->r = r; data->flor->g = g; data->flor->b = b;
        data->flor->rgb = (r << 16) | (g << 8) | b;
    }
    else if (type == 'C')
    {
        if (data->ceiling->r != -1) ft_error("Duplicate ceiling color");
        data->ceiling->r = r; data->ceiling->g = g; data->ceiling->b = b;
        data->ceiling->rgb = (r << 16) | (g << 8) | b;
    }
    return (1);
}

int is_map_line(char *line)
{
    char *p = skip_ws(line);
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


char **realloc_map(char **old, int count, char *newline)
{
    char **newmap = malloc(sizeof(char*) * (count + 2));
    int i = 0;
    while (i < count)
    {
        newmap[i] = old[i];
        i++;
    }
    newmap[i++] = ft_strdup(newline);
    newmap[i] = NULL;
    free(old);
    return newmap;
}

void parse_map(char *filename, s_parser_data *data)
{
    int fd = open(filename, O_RDONLY);
    char *line;
    int in_map = 0;

    if (fd < 0)
        ft_error("Cannot open file");

    while ((line = get_next_line(fd)))
    {
        if (*line == '\n') { free(line); continue; }

        if (!in_map)
        {
            if (path_texter(line, data) || path_color(line, data))
            {
                free(line);
                continue;  
			}
            else if (is_map_line(line))
            {
                in_map = 1;
                data->map = realloc_map(data->map, data->map_height, line);
                data->map_height++;
            }
            else
                ft_error("Unknown identifier");
        }
        else
        {
            if (!is_map_line(line))
                ft_error("Invalid line inside map");
            data->map = realloc_map(data->map, data->map_height, line);
            data->map++;
        }
        free(line);
    }
    close(fd);

}

int main(int argc, char *argv[])
{
    s_parser_data data;

    check_args(argc, argv);
    init_data(&data);
    parse_map(argv[1], &data);
	ft_printf("done\n");
    // todo: validate_config(data) -> check textures and colors all set
    // todo: validate_map(data->map)

    return (0);
}

