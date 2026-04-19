#include "env.h"
#include "env_pack.h"
#include "libft.h"
#include "minishell.h"

t_env	*envar_in(t_env *env, char *key)
{
	while (env)
	{
		if (ft_strcmp(env->key, key) == 0)
		{
			return (env);
		}
		env = env->next;
	}
	return (NULL);
}

t_env	*get_envar(char *key)
{
	t_env	*node;

	node = g_global_var.env;
	while (node)
	{
		if (node->exists && ft_strcmp(node->key, key) == 0)
		{
			return (node);
		}
		node = node->next;
	}
	return (NULL);
}

int	env_len(void)
{
	t_env	*list;
	int		i;

	list = g_global_var.env;
	i = 0;
	while (list)
	{
		i++;
		list = list->next;
	}
	return (i);
}

char	*kv_to_str(t_env *env)
{
	char	*result;
	char	*i;

	result = ft_strjoin(env->key, "=");
	if (result == NULL)
		return (NULL);
	i = result;
	if (env->value == NULL)
		result = ft_strjoin(i, "");
	else
		result = ft_strjoin(i, env->value);
	return (result);
}

char	**get_env(void)
{
	char	**list;
	t_env	*env;
	int		i;

	env = g_global_var.env;
	i = 0;
	list = gc_alloc((env_len() + 1) * sizeof(char *));
	if (list == NULL)
		return (NULL);
	while (env)
	{
		if (env->exists)
		{
			list[i] = kv_to_str(env);
			if (list[i++] == NULL)
			{
				return (NULL);
			}
		}
		env = env->next;
	}
	list[i] = NULL;
	return (list);
}
