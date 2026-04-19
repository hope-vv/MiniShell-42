#ifndef ENV_PACK_H
# define ENV_PACK_H

# include "env.h"
# include "libft.h"
# include "minishell.h"
# include <stddef.h>

t_env	*add_env_var(char *key, char *value, t_env *prev);
void	addback(t_env *new);
t_env	*last_envar(t_env *env);
t_env	*create_env1(char **env, int i, t_env *head);
t_env	*create_env(char **env);
void	delete_envar(char *key);
t_env	*envar_in(t_env *env, char *key);
t_env	*get_envar(char *key);
int		env_len(void);
void	freenvlist(char **list);
char	*kv_to_str(t_env *env);
char	**get_env(void);

#endif
