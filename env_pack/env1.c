#include "env_pack.h"

t_env	*add_env_var(char *key, char *value, t_env *prev)
{
	t_env	*env;

	env = gc_alloc(sizeof(t_env));
	if (env == NULL)
	{
		return (NULL);
	}
	env->exists = 1;
	env->key = key;
	env->value = value;
	env->prev = prev;
	env->next = NULL;
	return (env);
}

void	addback(t_env *new)
{
	t_env	*node;

	node = last_envar(g_global_var.env);
	if (node)
		node->next = new;
	else
		g_global_var.env = new;
}

t_env	*last_envar(t_env *env)
{
	while (env && env->next)
		env = env->next;
	return (env);
}

t_env	*create_env1(char **env, int i, t_env *head)
{
	t_env	*new;
	char	*key;
	char	*value;

	new = NULL;
	key = substr_char(env[i], '=');
	if (key == NULL)
		return (write(2, "malloc failed\n", 15), NULL);
	value = ft_strchr(env[i], '=');
	if (value)
		value++;
	else
		value = "";
	new = add_env_var(key, value, last_envar(head));
	if (new == NULL)
		return (write(2, "malloc failed\n", 15), NULL);
	addback(new);
	return (g_global_var.env);
}

t_env	*create_env(char **env)
{
	int		i;
	t_env	*head;

	if (env == NULL)
		return (NULL);
	i = 0;
	head = NULL;
	while (env[i])
	{
		if (create_env1(env, i, g_global_var.env) == NULL)
			return (NULL);
		i++;
	}
	return (head);
}
