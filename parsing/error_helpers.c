#include "minishell.h"

int	char_count(char *str, char c)
{
	int	i;
	int	count;

	count = 0;
	i = 0;
	while (str[i])
	{
		if (str[i] == c)
			count++;
		i++;
	}
	if (ft_strlen(str) == count)
		return (-1);
	return (0);
}

char	*adjac_help(char a, char b)
{
	if (a && b && a == '>' && b == '<')
		return ("<");
	if (a && b && a == '<' && b == '>')
		return (">");
	if (a && b && a == '&' && b == '&')
		return ("&");
	if (a && b && a == ';' && b == ';')
		return (";;");
	if (a && b && a == '(' && b == ')')
		return ("()");
	if (a && b && a == ')' && b == '(')
		return (")(");
	return (NULL);
}

char	*is_even(char *str)
{
	int	count;
	int	count2;
	int	i;

	count = 0;
	count2 = 0;
	i = 0;
	while (str[i])
	{
		if (str[i] && str[i] == '(')
			count++;
		if (str[i] && str[i] == ')')
			count2++;
		i++;
	}
	if (count > count2)
		return ("(");
	if (count < count2)
		return (")");
	return (NULL);
}

static char	*adjacent_char(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (adjac_help(str[i], str[i + 1]))
			return (adjac_help(str[i], str[i + 1]));
		i++;
	}
	return (NULL);
}

char	*check_red(char *str)
{
	if (char_count(str, '<'))
	{
		if (ft_strlen(str) == 3)
			return ("newline");
		else if (ft_strlen(str) == 4)
			return ("<");
		else if (ft_strlen(str) == 5)
			return ("<<");
		else if (ft_strlen(str) > 5)
			return ("<<<");
	}
	else if (char_count(str, '>'))
	{
		if (ft_strlen(str) == 3 || ft_strlen(str) == 4)
			return (">");
		else if (ft_strlen(str) > 4)
			return (">>");
	}
	else if (adjacent_char(str))
		return (adjacent_char(str));
	else if (is_even(str))
		return (is_even(str));
	return (NULL);
}
