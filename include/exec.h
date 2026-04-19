#ifndef EXEC_H
# define EXEC_H

# include "builtin.h"
# include "env.h"
# include "minishell.h"
# include <fcntl.h>
# include <signal.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/wait.h>
# include <unistd.h>

/* Function Prototypes */
int		is_builtin(char *cmd);
void	exec_builtin(t_list *list);
int		is_path(char *text);
char	**get_envpaths(void);
char	*addchar(char *text, char c);
char	*create_path(char *cmd, char **path, int i);
char	*get_path(char *text, int flag);
int		openinfile(t_file *file);
int		openoutfile(t_file *file);
void	ft_execve(char *path, t_list *list, int in, int out);
int		execone(t_list *list, int in, int out);
void	ft_exec(t_list *list);
void	my_exit(int code);
void	ft_printf_2(int fd2, char *text, char *cmd);
void	check_error(char *path, char *cmd);
void	handle_ctrl_c_v2(int sig);
int		ft_exec1(t_list *list);
int		ft_exec2(t_list *list);
void	last_cmd_pipline(t_list *list);
void	child(t_list *list, int in_put, int *pip);
void	ft_pipe(t_list *list, int *pip);
void	ft_exec3(t_list *list);
int		openinfile(t_file *file);
int		openoutfile(t_file *file);
int		is_builtin(char *cmd);
void	exec_builtin(t_list *list);
int		is_path(char *text);
char	**get_envpaths(void);
char	*addchar(char *text, char c);
char	*create_path(char *cmd, char **path, int i);
char	*get_path(char *text, int flag);
int		check_ambg(t_file **file);

#endif
