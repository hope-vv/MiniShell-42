#include "minishell.h"

char	*generate_name(void)
{
	char	*name;
	char	*temp;
	char	*num_str;
	char	*n;

	n = ft_strdup("/tmp/name");
	name = ft_strdup("/tmp/name");
	if (!name)
		return (NULL);
	while (!access(name, F_OK))
	{
		num_str = ft_itoa(g_global_var.i);
		if (!num_str)
			return (NULL);
		temp = ft_strjoin(n, num_str);
		if (!temp)
			return (NULL);
		name = temp;
		g_global_var.i++;
	}
	return (name);
}

void	handle_ctrl_c(int sig)
{
	(void)sig;
	printf("\n");
	gc_clean();
	exit(130);
}

void	child_proces(int fd, char *delm)
{
	char	*line;

	signal(SIGINT, handle_ctrl_c);
	while (1)
	{
		line = readline("heredoc> ");
		if (!line)
			break ;
		if (!ft_strncmp(line, delm, ft_strlen(delm)))
			break ;
		write(fd, line, strlen(line));
		write(fd, "\n", 1);
		free(line);
	}
	if (!line)
		printf("warning: heredoc delimited by end-of-file (%s)\n", delm);
	close(fd);
	gc_clean();
	exit(0);
}

void	init_seg(t_list *list)
{
	t_list	*curr;
	t_file	*file;

	curr = list;
	while (curr)
	{
		file = curr->file;
		while (file)
		{
			file->sig_c = 1;
			file = file->next;
		}
		curr = curr->next;
	}
}
