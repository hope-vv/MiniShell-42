#include "minishell.h"

char	*substr_char(char *text, char c)
{
	int		i;
	char	*result;

	i = 0;
	result = gc_alloc(strlen_char(text, c) + 1);
	if (result == NULL)
		return (NULL);
	while (text[i] && i < strlen_char(text, c))
	{
		result[i] = text[i];
		i++;
	}
	result[i] = 0;
	return (result);
}

char	*ft_strchr(char *txt, char c)
{
	int	i;

	i = 0;
	while (txt && txt[i])
	{
		if (txt[i] == c)
		{
			return (txt + i);
		}
		i++;
	}
	if (txt && !c)
		return (txt + i);
	return (NULL);
}

void	ft_putstr(char *text)
{
	int	i;

	i = 0;
	while (text && text[i])
		write(1, text + i++, 1);
}

void	*ft_calloc(size_t count, size_t size)
{
	char	*area;
	int		i;

	area = malloc(count * size);
	if (area)
	{
		i = 0;
		while ((size_t)i < (size_t)(count * size))
			area[i++] = 0;
	}
	return (area);
}

char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	char	*str;
	size_t	i;
	size_t	s_len;

	if (!s)
		return (NULL);
	s_len = ft_strlen(s);
	if (s_len < start)
		return (ft_strdup(""));
	if (len > s_len - start)
		len = s_len - start;
	str = gc_alloc(len + 1);
	if (!str)
		return (NULL);
	i = 0;
	while (s[start] && i < len)
		str[i++] = s[start++];
	str[i] = '\0';
	return (str);
}
