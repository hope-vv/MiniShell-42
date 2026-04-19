#include "exec.h"

void	my_exit(int code)
{
	gc_clean();
	exit(code);
}

void	ft_execve(char *path, t_list *list, int in, int out);

int	execone(t_list *list, int in, int out)
{
	char	*cmd;

	if (list && list->argument)
	{
		if (in == -1)
			in = openinfile(list->file);
		if (out == -1)
			out = openoutfile(list->file);
		if (is_builtin(list->argument[0]))
		{
			if (out == -1 || in == -1)
				return (g_global_var.exit_status = 1, 0);
			return (exec_builtin(list), 0);
		}
		cmd = list->argument[0];
		if (is_path(list->argument[0]) == 0)
		{
			cmd = get_path(list->argument[0], 1);
			if (cmd == NULL)
				cmd = list->argument[0];
		}
		my_exit((ft_execve(cmd, list, in, out), 1));
	}
	return (0);
}

void	ft_printf_2(int fd2, char *text, char *cmd)
{
	int		fd[2];
	char	buf[1024];
	int		n;

	pipe(fd);
	write(fd[1], "minishell:", 10);
	write(fd[1], cmd, ft_strlen(cmd));
	write(fd[1], text, ft_strlen(text));
	n = read(fd[0], buf, 1024);
	buf[n * (n > 0)] = 0;
	close(fd[0]);
	close(fd[1]);
	write(fd2, buf, ft_strlen(buf));
}

void	check_error(char *path, char *cmd)
{
	if (path && cmd)
	{
		if (access(path, F_OK) == -1 || is_path(path) == 0)
		{
			ft_printf_2(2, ": command not found\n", cmd);
			gc_clean();
			my_exit(127);
		}
		else if (access(path, X_OK) == -1)
		{
			ft_printf_2(2, ": Permission denied\n", cmd);
			gc_clean();
			my_exit(126);
		}
		ft_printf_2(2, ":  not command\n", cmd);
		gc_clean();
		my_exit(127);
	}
}
