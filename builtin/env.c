#include "builtin.h"
#include "libft.h"
#include "minishell.h"

void	env(void)
{
	t_env	*env;

	env = g_global_var.env;
	while (env)
	{
		if (env->value && env->exists)
		{
			ft_putstr(env->key);
			ft_putstr("=");
			ft_putstr(env->value);
			ft_putstr("\n");
		}
		env = env->next;
	}
	g_global_var.exit_status = 0;
}
