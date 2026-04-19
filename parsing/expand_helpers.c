#include "minishell.h"

char	*ft_getenv(char *str)
{
	t_env	*curr;

	curr = g_global_var.env;
	while (curr)
	{
		if (!ft_strncmp(str, curr->key, ft_strlen(str)))
			return (curr->value);
		curr = curr->next;
	}
	if (!curr)
		return (NULL);
	return (NULL);
}

char	*copy_begin(char *src, int end)
{
	char	*dest;
	int		i;

	i = 0;
	if (!src || end > ft_strlen(src))
		return (NULL);
	dest = (char *)gc_alloc(sizeof(char) * (end + 1));
	if (!dest)
		return (NULL);
	while (src[i] && i < end)
	{
		dest[i] = src[i];
		i++;
	}
	dest[i] = '\0';
	return (dest);
}

static int	is_c(char c)
{
	if ((c && c != ' ' && c != '\t' && c != '$' && c != '\'' && c != '\"'
			&& c != '=' && c != '/' && c != ';' && c != '&' && c != '+'
			&& c != '-' && c != '\\' && c != ']'))
		return (1);
	return (0);
}

char	*expand_token_1(char *str, int *i, int *end)
{
	int		start;
	int		exit_status;
	char	*exit_str;
	char	*envr;
	char	*word;

	envr = NULL;
	(*i)++;
	if (str[*i] && str[*i] == '?')
	{
		exit_status = g_global_var.exit_status;
		exit_str = ft_itoa(exit_status);
		envr = exit_str;
		*end = (*i) + 1;
	}
	else
	{
		start = *i;
		while (str[*i] && is_c(str[*i]))
			(*i)++;
		*end = *i;
		word = copy_str(str, start, (*end) - 1);
		envr = ft_getenv(word);
	}
	return (envr);
}
