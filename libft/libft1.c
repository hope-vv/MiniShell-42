#include "minishell.h"

char	*ft_strcat(char *s1, char *s2)
{
	char	*str1;
	char	*str2;
	char	*ptr;
	char	*start;
	size_t	len;

	if (!s1 && !s2)
		return (NULL);
	if (!s1)
		return (s2);
	if (!s2)
		return (s1);
	str1 = s1;
	str2 = s2;
	len = ft_strlen(str1) + ft_strlen(str2);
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

size_t	nb_len(int nb)
{
	int	len;

	len = 0;
	if (nb <= 0)
		len++;
	while (nb)
	{
		len++;
		nb /= 10;
	}
	return (len);
}

char	*ft_itoa(int n)
{
	int		len;
	char	*str;
	long	nb;

	len = nb_len(n);
	nb = n;
	str = gc_alloc(sizeof(char) * (len + 1));
	if (!str)
		return (NULL);
	if (nb < 0)
	{
		str[0] = '-';
		nb = -nb;
	}
	if (nb == 0)
		str[0] = '0';
	str[len] = '\0';
	len = len - 1;
	while (nb)
	{
		str[len] = nb % 10 + '0';
		len--;
		nb = nb / 10;
	}
	return (str);
}

void	ft_lstclear(t_list **lst)
{
	t_list	*current;

	if (!*lst)
		return ;
	if (lst)
	{
		current = *lst;
		while (*lst)
		{
			current = (*lst)->next;
			free(*lst);
			*lst = current;
		}
	}
}

int	in(char *text, char c)
{
	int	i;

	i = 0;
	while (text[i] && text[i] != c)
		i++;
	return (text[i] == c);
}
