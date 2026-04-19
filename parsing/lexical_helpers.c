#include "minishell.h"

int	is_space(char c)
{
	if (c == ' ' || (c >= 7 && c <= 13))
		return (1);
	return (0);
}

char	*copy_str(char *src, int start, int end)
{
	char	*dest;
	int		i;
	int		alloc;

	alloc = end - start;
	i = 0;
	if (!src || start < 0 || end < start)
		return (NULL);
	dest = (char *)gc_alloc(sizeof(char) * (alloc + 2));
	if (!dest)
		return (NULL);
	while (src[start] && start <= end)
	{
		dest[i] = src[start];
		i++;
		start++;
	}
	dest[i] = '\0';
	return (dest);
}

char	*copy_char(char src)
{
	char	*dest;

	if (!src)
		return (NULL);
	dest = (char *)gc_alloc(sizeof(char) + 1);
	if (!dest)
		return (NULL);
	dest[0] = src;
	dest[1] = '\0';
	return (dest);
}

char	*copy_left(char *src, int start)
{
	char	*dest;
	int		i;
	int		alloc;

	alloc = ft_strlen(src) - start;
	i = 0;
	if (!src || start < 0)
		return (NULL);
	dest = (char *)gc_alloc(sizeof(char) * (alloc + 1));
	if (!dest)
		return (NULL);
	while (src[start])
	{
		dest[i] = src[start];
		i++;
		start++;
	}
	dest[i] = '\0';
	return (dest);
}
