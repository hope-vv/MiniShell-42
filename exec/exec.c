#include "builtin.h"
#include "env.h"
#include "exec.h"
#include "minishell.h"
#include <fcntl.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>

void	child(t_list *list, int in_put, int *pip)
{
	if (list && g_global_var.pid == 0)
	{
		if (in_put && dup2(in_put, 0) == -1)
		{
			perror("dup2");
			gc_clean();
			my_exit(1);
		}
		if (list->next && dup2(pip[1], 1) == -1)
		{
			perror("dup2");
			my_exit(1);
		}
		close(pip[1]);
		close(pip[0]);
		execone(list, -1, -1);
		if (is_builtin(list->argument[0]))
			my_exit(g_global_var.exit_status);
		my_exit(1);
	}
}

void	ft_pipe(t_list *list, int *pip)
{
	if (list && list->next && pipe(pip) == -1)
	{
		perror("pipe");
		my_exit(1);
	}
}

void	ft_exec3(t_list *list)
{
	int	pip[2];
	int	in_put;
	int	i;

	in_put = 0;
	i = 0;
	while (list)
	{
		ft_pipe(list, pip);
		g_global_var.pid = fork();
		signal(SIGINT, handle_ctrl_c_v2);
		signal(SIGQUIT, handle_ctrl_c_v2);
		if (g_global_var.pid == -1)
			my_exit((perror("pipe"), 1));
		child(list, in_put, pip);
		close(pip[1]);
		if (in_put)
			close(in_put);
		last_cmd_pipline(list);
		in_put = pip[0];
		g_global_var.pid = -1;
		i++;
		list = list->next;
	}
}

void	ft_exec(t_list *list)
{
	if (ft_exec1(list))
		return ;
	if (ft_exec2(list))
		return ;
	ft_exec3(list);
	while (wait(NULL) > 0)
		;
}
