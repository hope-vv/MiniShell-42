#ifndef EXPORT_H
# define EXPORT_H

# include "env.h"
# include <stddef.h>

int		is_in(char **arr, char *key, int index);
int		in(char *text, char c);
t_env	*getfirst(t_env *env, char **arr, int index);
void	print(t_env *env);
void	export_print(t_env *e);
size_t	listlen(char **list);
size_t	listlenv2(char **list);
char	*listjoin(char **list);
int		checker(char *text);
void	export1(char **list);
void	export(char **list);

#endif
