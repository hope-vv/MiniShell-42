#include "minishell.h"

void	gc_fileaddback(t_collector **files, t_collector *new)
{
	t_collector	*current;

	if (!new || !files)
		return ;
	if (!*files)
	{
		*files = new;
		return ;
	}
	current = *files;
	while (current->next)
		current = current->next;
	current->next = new;
}

t_collector	*gc_filenew(char *content)
{
	t_collector	*new_node;

	new_node = (t_collector *)gc_alloc(sizeof(t_collector));
	if (!new_node)
		return (NULL);
	new_node->memory = content;
	new_node->next = NULL;
	return (new_node);
}

void	env_struct(t_env **envr, char *key_str, char *value_str)
{
	t_env	*new;

	new = envsnew(key_str, value_str);
	envsadd_back(envr, new);
}

void	init_global(void)
{
	g_global_var.garbage = NULL;
	g_global_var.exit_status = 0;
	g_global_var.out = dup(1);
	g_global_var.in = dup(0);
	g_global_var.files = NULL;
}

void	initiale_env(char **env)
{
	int		i;
	int		j;
	char	*key_str;
	char	*value_str;
	t_env	**envirement;

	i = 0;
	j = 0;
	init_global();
	envirement = (t_env **)gc_alloc(sizeof(t_env *));
	*envirement = NULL;
	while (env[i])
	{
		j = 0;
		while (env[i][j] && env[i][j] != '=')
			j++;
		key_str = copy_str(env[i], 0, j - 1);
		value_str = copy_left(env[i], j + 1);
		env_struct(envirement, key_str, value_str);
		i++;
	}
	g_global_var.env = *envirement;
}
