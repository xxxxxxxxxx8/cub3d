#include "cub3d.h"

char *ft_strstr(const char *haystack, const char *needle)
{
	int i;
	int j;

	if (!haystack || !needle)
		return (NULL);
	if (*needle == '\0')
		return ((char *)haystack);
	
	i = 0;
	while (haystack[i])
	{
		j = 0;
		while (haystack[i + j] && needle[j] && haystack[i + j] == needle[j])
			j++;
		if (needle[j] == '\0')
			return ((char *)&haystack[i]);
		i++;
	}
	return (NULL);
}

int ft_strcmp(const char *s1, const char *s2)
{
	int i;

	if (!s1 || !s2)
		return (0);
	i = 0;
	while (s1[i] && s2[i] && s1[i] == s2[i])
		i++;
	return ((unsigned char)s1[i] - (unsigned char)s2[i]);
}

void *ft_realloc(void *ptr, size_t old_size, size_t new_size)
{
	void *new_ptr;
	size_t copy_size;

	if (new_size == 0)
	{
		free(ptr);
		return (NULL);
	}
	if (!ptr)
		return (malloc(new_size));
	
	new_ptr = malloc(new_size);
	if (!new_ptr)
		return (NULL);
	
	copy_size = old_size < new_size ? old_size : new_size;
	ft_memcpy(new_ptr, ptr, copy_size);
	free(ptr);
	return (new_ptr);
}

static int	count_words(char *str)
{
	int	i;
	int	word_count;

	i = 0;
	word_count = 0;
	while (str[i])
	{
		while (str[i] && ft_isspace(str[i]))
			i++;
		if (str[i])
		{
			word_count++;
			while (str[i] && !ft_isspace(str[i]))
				i++;
		}
	}
	return (word_count);
}

char	**ft_split_whitespace(char *str)
{
	char	**result;
	int		count;
	int		i;
	int		start;
	int		word_count;

	count = 0;
	i = 0;
	word_count = count_words(str);
	result = malloc(sizeof(char*) * (word_count + 1));
	if (!result)
		return (NULL);
	while (str[i] && count < word_count)
	{
		while (str[i] && ft_isspace(str[i]))
			i++;
		if (str[i])
		{
			start = i;
			while (str[i] && !ft_isspace(str[i]))
				i++;
			result[count] = ft_substr(str, start, i - start);
			count++;
		}
	}
	result[count] = NULL;
	return (result);
}
