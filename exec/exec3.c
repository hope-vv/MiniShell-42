#include "exec.h"

int		get_exit_status(int exit_status);

void	handle_ctrl_c_v2(int sig)
{
	(void)sig;
	write(1, "\n", 1);
}

void	ft_execve(char *path, t_list *list, int in, int out)
{
	char	**envlist;

	envlist = NULL;
	envlist = get_env();
	if (in == -1 || out == -1)
	{
		my_exit(1);
	}
	execve(path, list->argument, envlist);
	check_error(path, list->argument[0]);
}

int	ft_exec1(t_list *list)
{
	if (list && list->argument && list->next == NULL
		&& is_builtin(list->argument[0]))
	{
		execone(list, -1, -1);
		dup2(g_global_var.out, 1);
		dup2(g_global_var.in, 0);
		return (1);
	}
	return (0);
}

int	ft_exec2(t_list *list)
{
	int	exit_status;

	exit_status = 0;
	if (list && list->next == NULL)
	{
		g_global_var.pid = fork();
		signal(SIGINT, handle_ctrl_c_v2);
		signal(SIGQUIT, handle_ctrl_c_v2);
		if (g_global_var.pid == 0)
		{
			execone(list, -1, -1);
			my_exit(1);
		}
		waitpid(g_global_var.pid, &exit_status, 0);
		g_global_var.exit_status = get_exit_status(exit_status);
		g_global_var.pid = -1;
		return (1);
	}
	return (0);
}

void	last_cmd_pipline(t_list *list)
{
	int	exit_status;

	exit_status = 0;
	if (list && list->next == NULL)
	{
		waitpid(g_global_var.pid, &exit_status, 0);
		g_global_var.exit_status = get_exit_status(exit_status);
		g_global_var.pid = -1;
	}
}
