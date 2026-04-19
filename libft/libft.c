#include "minishell.h"

size_t	ft_strlcpy(char *dest, char *src, size_t len)
{
	size_t	i;

	i = 0;
	if (len != 0)
	{
		while (src[i] != '\0' && i < len)
		{
			dest[i] = src[i];
			i++;
		}
	}
	if (i < len)
		dest[i] = '\0';
	while (src[i] != '\0')
		i++;
	return (i);
}

int	ft_strlen(char const *str)
{
	int	i;

	i = 0;
	while (str && str[i])
		i++;
	return (i);
}

int	ft_strncmp(char *s1, char *s2, size_t n)
{
	if (!s1 || !s2)
		return (-1);
	if (ft_strlen((char *)s1) != ft_strlen((char *)s2))
		return (-1);
	while (*s1 && *s2 && (*s1 == *s2) && n)
	{
		s1++;
		s2++;
		n--;
	}
	if (n == 0)
		return (0);
	else
		return (*(unsigned char *)s1 - *(unsigned char *)s2);
}

char	*ft_strdup(char *src)
{
	char	*dest;
	char	*start_ptr;
	size_t	len;

	if (!src)
		return (NULL);
	len = ft_strlen(src);
	dest = (char *)gc_alloc(sizeof(char) * (len + 1));
	if (!dest)
		return (NULL);
	start_ptr = dest;
	while (*src)
		*dest++ = *src++;
	*dest = '\0';
	return (start_ptr);
}

char	*ft_strjoin(char *s1, char *s2)
{
	char	*str1;
	char	*str2;
	char	*ptr;
	char	*start;
	size_t	len;

	str1 = (char *)s1;
	str2 = (char *)s2;
	len = ft_strlen(str1) + ft_strlen(str2);
	if (!str1 || !str2)
		return (NULL);
	ptr = (char *)gc_alloc(sizeof(char) * (len + 1));
	if (!ptr)
		return (NULL);
	start = ptr;
	while (*str1)
		*start++ = *str1++;
	while (*str2)
		*start++ = *str2++;
	*start = '\0';
	return (ptr);
}
