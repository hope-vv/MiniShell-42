#include "export.h"
#include "minishell.h"

int	is_in(char **arr, char *key, int index)
{
	int	i;

	i = 0;
	if (ft_strcmp(key, "_") == 0)
		return (1);
	while (arr && arr[i] && key && i < index)
		if (ft_strcmp(arr[i++], key) == 0)
			return (1);
	return (0);
}

size_t	listlen(char **list)
{
	size_t	len;
	int		i;

	len = 0;
	i = 0;
	while (list && list[i])
	{
		len += ft_strlen(list[i++]);
	}
	return (len);
}

t_env	*getfirst(t_env *env, char **arr, int index)
{
	t_env	*first;

	first = NULL;
	if (index > 1023)
		return (NULL);
	while (env)
	{
		if (is_in(arr, env->key, index) == 0)
		{
			if (first == NULL || ft_strcmp(env->key, first->key) < 0)
			{
				first = env;
			}
		}
		env = env->next;
	}
	return (first);
}

void	print(t_env *env)
{
	if (env->exists)
	{
		ft_putstr(env->key);
		if (env->value)
		{
			ft_putstr("=");
			ft_putstr(env->value);
		}
		ft_putstr("\n");
	}
}

void	export_print(t_env *e)
{
	int		i;
	t_env	*env;
	char	*arr[1024];

	i = 0;
	while (i < 1024)
		arr[i++] = 0;
	i = 0;
	env = getfirst(e, arr, 0);
	while (env)
	{
		print(env);
		arr[i] = env->key;
		i++;
		env = getfirst(e, arr, i);
	}
}
