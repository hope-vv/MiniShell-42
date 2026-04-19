#include "minishell.h"

void	process_herdoc_1(char *name, t_file *file, int fd, int status)
{
	if (WEXITSTATUS(status))
	{
		unlink(name);
		unlink(file->file);
		close(fd);
		g_global_var.exit_status = 130;
		g_global_var.stop = 1;
	}
}

void	init_colloctor(char *name)
{
	t_collector	*name_file;

	name_file = gc_alloc(sizeof(t_alloc));
	name_file = gc_filenew(name);
	gc_fileaddback(&g_global_var.files, name_file);
}

void	process_herdoc1(int fd, char *name, t_file **file)
{
	close(fd);
	(*file)->fd = fd;
	(*file)->file = name;
	init_colloctor(name);
}

void	process_herdoc(t_file **file, int pid)
{
	int		fd;
	char	*delm;
	int		status;
	char	*name;

	status = 0;
	delm = (*file)->delm;
	name = generate_name();
	if (!name)
		return ;
	fd = open(name, O_CREAT | O_TRUNC | O_RDWR, 0777);
	if (fd == -1)
		return ;
	signal(SIGINT, SIG_IGN);
	pid = fork();
	if (!pid)
		child_proces(fd, delm);
	else
	{
		waitpid(pid, &status, 0);
		process_herdoc_1(name, *file, fd, status);
	}
	process_herdoc1(fd, name, file);
}

void	here_doc(t_list *tokens)
{
	t_list	*curr;
	t_file	*curr_file;
	int		pid;

	curr = tokens;
	pid = 0;
	while (curr && !g_global_var.stop)
	{
		curr_file = curr->file;
		while (curr_file && g_global_var.stop == 0)
		{
			if (curr_file->type == HERE_DOC)
			{
				process_herdoc(&curr_file, pid);
				if (g_global_var.stop == 1)
				{
					init_seg(tokens);
					return ;
				}
			}
			curr_file = curr_file->next;
		}
		curr = curr->next;
	}
}
