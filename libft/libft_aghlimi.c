#include "minishell.h"

int	ft_strcmp(char *s1, char *s2)
{
	int	i;

	i = 0;
	if (s1 == NULL || s2 == NULL)
		return (-1);
	while (s1[i] && s1[i] == s2[i])
		i++;
	return (s1[i] - s2[i]);
}

int	strlen_char(char *text, char c)
{
	int	i;

	i = 0;
	while (text && text[i] && text[i] != c)
		i++;
	return (i);
}

int	ft_atoi(const char *str)
{
	int	number;
	int	index;
	int	sign;

	index = 0;
	number = 0;
	sign = 1;
	while ((str[index] >= 9 && str[index] <= 13) || str[index] == ' ')
		index++;
	if (str[index] == '-' || str[index] == '+')
		if (str[index++] == '-')
			sign = -1;
	while (str[index] >= '0' && str[index] <= '9')
		number = number * 10 + str[index++] - '0';
	return (number * sign);
}

int	is_empty(char *text)
{
	int	i;

	i = 0;
	while ((text[i] >= 9 && text[i] <= 13) || text[i] == ' ')
		i++;
	return (text[i] == 0);
}
