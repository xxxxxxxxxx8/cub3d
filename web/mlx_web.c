/* MiniLibX for the browser: the same functions, drawn on a canvas by mlx.js. */

#include "minilibx-linux/mlx.h"
#include <fcntl.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <unistd.h>

#define FROM_JS(name) __attribute__((import_module("web"), import_name(name)))
#define TO_JS(name) __attribute__((export_name(name)))
#define OPAQUE 0xff000000u

FROM_JS("window") void	js_window(int width, int height, const char *title);
FROM_JS("clear") void	js_clear(void);
FROM_JS("draw") void	js_draw(const uint32_t *pixels, int width, int height, int x, int y);
FROM_JS("run") void		js_run(void);
FROM_JS("stop") void	js_stop(void);
FROM_JS("open") int		js_open(const char *path);
FROM_JS("read") int		js_read(int fd, void *buffer, size_t size);

typedef struct s_image
{
	int			width;
	int			height;
	uint32_t	*pixels;
	uint32_t	*canvas;
}	t_image;

typedef struct s_hook
{
	int		(*handler)();
	void	*data;
}	t_hook;

enum { KEY_PRESS = 2, KEY_RELEASE = 3, EVENTS = 36 };

static t_hook	g_hooks[EVENTS];
static t_hook	g_loop;

int	open(const char *path, int flags, ...)
{
	(void)flags;
	return (js_open(path));
}

ssize_t	read(int fd, void *buffer, size_t size)
{
	return (js_read(fd, buffer, size));
}

int	close(int fd)
{
	(void)fd;
	return (0);
}

void	*mlx_init(void)
{
	return (malloc(1));
}

void	*mlx_new_window(void *mlx, int width, int height, char *title)
{
	js_window(width, height, title);
	return (mlx);
}

int	mlx_clear_window(void *mlx, void *window)
{
	(void)mlx;
	(void)window;
	js_clear();
	return (0);
}

int	mlx_destroy_window(void *mlx, void *window)
{
	(void)mlx;
	(void)window;
	return (0);
}

int	mlx_destroy_display(void *mlx)
{
	(void)mlx;
	return (0);
}

void	*mlx_new_image(void *mlx, int width, int height)
{
	t_image	*image;

	(void)mlx;
	image = malloc(sizeof(*image));
	image->width = width;
	image->height = height;
	image->pixels = calloc(width * height, sizeof(uint32_t));
	image->canvas = calloc(width * height, sizeof(uint32_t));
	return (image);
}

int	mlx_destroy_image(void *mlx, void *image)
{
	(void)mlx;
	free(((t_image *)image)->pixels);
	free(((t_image *)image)->canvas);
	free(image);
	return (0);
}

char	*mlx_get_data_addr(void *image, int *bpp, int *line_length, int *endian)
{
	*bpp = 32;
	*line_length = ((t_image *)image)->width * 4;
	*endian = 0;
	return ((char *)((t_image *)image)->pixels);
}

int	mlx_put_image_to_window(void *mlx, void *window, void *image, int x, int y)
{
	t_image		*img;
	uint32_t	p;
	int			i;

	(void)mlx;
	(void)window;
	img = image;
	i = img->width * img->height;
	while (i--)
	{
		p = img->pixels[i];
		img->canvas[i] = OPAQUE | (p & 0xff00) | (p & 0xff) << 16 | (p >> 16 & 0xff);
	}
	js_draw(img->canvas, img->width, img->height, x, y);
	return (0);
}

static char	*read_file(const char *path)
{
	char	*text;
	int		fd;
	int		got;
	size_t	size;

	fd = js_open(path);
	if (fd < 0)
		return (NULL);
	text = NULL;
	size = 0;
	do
	{
		text = realloc(text, size + 65537);
		got = js_read(fd, text + size, 65536);
		size += got;
	}
	while (got > 0);
	text[size] = '\0';
	return (text);
}

static char	*next_string(char **cursor)
{
	char	*start;
	char	*end;

	start = strchr(*cursor, '"');
	if (!start)
		return (NULL);
	end = strchr(++start, '"');
	if (!end)
		return (NULL);
	*end = '\0';
	*cursor = end + 1;
	return (start);
}

static uint32_t	read_colour(const char *name)
{
	int	grey;

	if (*name == '#')
		return (OPAQUE | strtoul(name + 1, NULL, 16));
	if (!strcasecmp(name, "white"))
		return (0xffffffff);
	if (!strcasecmp(name, "gainsboro"))
		return (0xffdcdcdc);
	if (!strcasecmp(name, "dimgray"))
		return (0xff696969);
	if (!strcasecmp(name, "gray"))
		return (0xffbebebe);
	if (!strcasecmp(name, "lightgray"))
		return (0xffd3d3d3);
	if (!strcasecmp(name, "navy"))
		return (0xff000080);
	if (strncasecmp(name, "gray", 4))
		return (OPAQUE);
	grey = (atoi(name + 4) * 255 + 50) / 100;
	return (OPAQUE | grey << 16 | grey << 8 | grey);
}

static int	symbol(const char *text, int length)
{
	if (length == 1)
		return ((unsigned char)text[0]);
	return ((unsigned char)text[0] | (unsigned char)text[1] << 8);
}

void	*mlx_xpm_file_to_image(void *mlx, char *path, int *width, int *height)
{
	static uint32_t	palette[65536];
	char			*file;
	char			*cursor;
	char			*line;
	t_image			*image;
	int				colours;
	int				length;

	file = read_file(path);
	if (!file)
		return (NULL);
	cursor = file;
	line = next_string(&cursor);
	if (!line || sscanf(line, "%d %d %d %d", width, height, &colours, &length) != 4)
		return (free(file), NULL);
	while (colours--)
	{
		line = next_string(&cursor);
		palette[symbol(line, length)] = read_colour(strstr(line + length, "c ") + 2);
	}
	image = mlx_new_image(mlx, *width, *height);
	for (int y = 0; y < *height; y++)
	{
		line = next_string(&cursor);
		for (int x = 0; x < *width; x++)
			image->pixels[y * *width + x] = palette[symbol(line + x * length, length)];
	}
	free(file);
	return (image);
}

int	mlx_hook(void *window, int event, int mask, int (*handler)(), void *data)
{
	(void)window;
	(void)mask;
	if (event < EVENTS)
		g_hooks[event] = (t_hook){handler, data};
	return (0);
}

int	mlx_key_hook(void *window, int (*handler)(), void *data)
{
	return (mlx_hook(window, KEY_RELEASE, 0, handler, data));
}

int	mlx_loop_hook(void *mlx, int (*handler)(), void *data)
{
	(void)mlx;
	g_loop = (t_hook){handler, data};
	return (0);
}

/* js_run never returns: it leaves main where it is and lets the browser call web_frame. */
int	mlx_loop(void *mlx)
{
	(void)mlx;
	js_run();
	return (0);
}

int	mlx_loop_end(void *mlx)
{
	(void)mlx;
	js_stop();
	return (0);
}

TO_JS("web_frame") void	web_frame(void)
{
	if (g_loop.handler)
		((int (*)(void *))g_loop.handler)(g_loop.data);
}

TO_JS("web_key") void	web_key(int pressed, int key)
{
	t_hook	hook;

	hook = g_hooks[pressed ? KEY_PRESS : KEY_RELEASE];
	if (hook.handler)
		((int (*)(int, void *))hook.handler)(key, hook.data);
}
