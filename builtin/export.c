#include "builtin.h"
#include "env.h"
#include "export.h"
#include "minishell.h"

size_t	listlenv2(char **list)
{
	int	i;

	i = 0;
	while (list && list[i])
		i++;
	return (i);
}

char	*listjoin(char **list)
{
	char	*text;
	int		i;
	int		j;
	int		x;

	text = gc_alloc(listlen(list) + 1 + listlenv2(list));
	if (text == NULL)
		return (NULL);
	i = 0;
	j = 0;
	x = 0;
	while (list[i])
	{
		j = 0;
		while (list[i][j])
		{
			text[x++] = list[i][j++];
		}
		i++;
		if (list[i])
			text[x++] = ' ';
	}
	text[x++] = 0;
	return (text);
}

int	checker(char *text)
{
	int		i;
	char	*t2;

	i = 0;
	while ((text[i] >= 9 && text[i] <= 13) || text[i] == ' ')
		i++;
	t2 = ft_strchr(text, '=');
	if (t2)
	{
		t2--;
		if (((t2[0] >= 9 && t2[0] <= 13) || t2[0] == ' '))
			return (0);
	}
	return ((text[i] >= 'a' && text[i] <= 'z') || (text[i] >= 'A'
			&& text[i] <= 'Z'));
}

void	export1(char **list)
{
	char	*key;
	t_env	*node;
	char	*value;
	char	*text;

	key = substr_char(list[0], '=');
	if (key == NULL)
		return ;
	node = envar_in(g_global_var.env, key);
	value = NULL;
	if (in(list[0], '='))
	{
		text = listjoin(list);
		value = ft_strchr(text, '=');
	}
	if (value && value++ && node)
		node->value = value;
	else
	{
		node = add_env_var(key, value, last_envar(g_global_var.env));
		if (!node)
			return ;
		addback(node);
	}
}

void	export(char **list)
{
	if (list && list[0])
	{
		if (!checker(list[0]))
		{
			write(2, "export:not valid\n", 18);
			g_global_var.exit_status = 2;
			return ;
		}
		export1(list);
	}
	else
		export_print(g_global_var.env);
	g_global_var.exit_status = 0;
}
