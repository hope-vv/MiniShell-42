#include "builtin.h"
#include "env.h"

void	delete_envar(char *key)
{
	t_env	*node;

	if (g_global_var.env == NULL)
		return ;
	node = g_global_var.env;
	while (key && node)
	{
		if (ft_strcmp(node->key, key) == 0)
		{
			node->exists = 0;
			return ;
		}
		node = node->next;
	}
}

void	unset(char **key)
{
	while (*key)
	{
		delete_envar(*key);
		key++;
	}
	g_global_var.exit_status = 0;
}
