#include "exec.h"

int	openinfile(t_file *file)
{
	int	in;

	in = 0;
	while (file)
	{
		if ((file->type == REDIRECT_IN || file->type == HERE_DOC)
			&& !file->sig_c)
		{
			if (file->type == REDIRECT_IN)
			{
				if (check_ambg(&file) == 1)
					return (write(2, "minishell :ambiguous redirect\n", 31),
						-1);
			}
			in = open(file->file, O_RDONLY);
			if (in == -1)
			{
				perror(file->file);
				return (-1);
			}
		}
		file = file->next;
	}
	if ((in != 0 && close((dup2(in, 0), in))) || 1)
		return (in);
}

int	openoutfile(t_file *file)
{
	int	out;

	out = 1;
	while (file)
	{
		if (file->type == REDIRECT_OUT)
		{
			if (check_ambg(&file))
				return (write(2, "minishell :ambiguous redirect\n", 31), -1);
			out = open(file->file, O_WRONLY | O_TRUNC | O_CREAT, 0644);
			if (out == -1)
				return (perror(file->file), -1);
		}
		if (file->type == APPEND)
		{
			if (check_ambg(&file) == 1)
				return (write(2, "minishell :ambiguous redirect\n", 31), -1);
			out = open(file->file, O_RDWR | O_APPEND | O_CREAT, 0644);
			if (out == -1)
				return (perror(file->file), -1);
		}
		file = file->next;
	}
	if ((out != 1 && close((dup2(out, 1), out))) || 1)
		return (out);
}

int	is_builtin(char *cmd)
{
	char const	*builtins[] = {"echo", "cd", "env", "exit", "export", "pwd",
		"unset", NULL};
	int			i;

	i = 0;
	while (cmd && builtins[i])
	{
		if (ft_strcmp(cmd, (char *)builtins[i]) == 0)
			return (1);
		i++;
	}
	return (0);
}

void	exec_builtin(t_list *list)
{
	if (list && ft_strcmp("echo", list->argument[0]) == 0)
		echo(list->argument + 1);
	if (list && ft_strcmp("cd", list->argument[0]) == 0)
		cd(list->argument + 1);
	if (list && ft_strcmp("env", list->argument[0]) == 0)
		env();
	if (list && ft_strcmp("exit", list->argument[0]) == 0)
		ft_exit(list->argument + 1);
	if (list && ft_strcmp("export", list->argument[0]) == 0)
		export(list->argument + 1);
	if (list && ft_strcmp("pwd", list->argument[0]) == 0)
		pwd();
	if (list && ft_strcmp("unset", list->argument[0]) == 0)
		unset(list->argument + 1);
}

int	is_path(char *text)
{
	int	i;

	i = 0;
	while (text && text[i] && text[i] != '/')
		i++;
	if (text && text[i] == '/')
		return (1);
	return (0);
}
