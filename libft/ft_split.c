#include "libft.h"
#include "libft_aghlimi.h"

static size_t	countword(const char *s, char c)
{
	size_t	number;
	int		index;

	index = 0;
	number = 0;
	if (s)
	{
		while (s[index])
		{
			if (s[index] != c && (index == 0 || s[index - 1] == c))
				number++;
			index++;
		}
	}
	return (number);
}

void	freesplit(char **list)
{
	size_t	i;

	i = 0;
	while (list[i])
	{
		free(list[i]);
		i++;
	}
	free(list);
}

static char	**splitloop(const char *s, char c, char **list)
{
	int		i;
	int		index;
	int		len;
	size_t	size;

	size = 0;
	i = 0;
	index = 0;
	while (s[i])
	{
		len = 0;
		while (s[i] == c)
			i++;
		index = i;
		while (s[i] != c && s[i] && len++ != -1)
			i++;
		list[size++] = ft_substr(s, index, len);
		if (!list[size - 1])
			return (freesplit(list), NULL);
		else if (ft_strlen(list[size - 1]) == 0)
			list[size - 1] = (free(list[size - 1]), NULL);
	}
	if (list[size - 1] != NULL)
		list[size] = NULL;
	return (list);
}

char	**ft_split(char const *s, char c)
{
	char	**list;

	if (!s)
		return (NULL);
	list = gc_alloc((countword(s, c) + 1) * sizeof(char *));
	if (!list)
		return (NULL);
	list = splitloop(s, c, list);
	return (list);
}
