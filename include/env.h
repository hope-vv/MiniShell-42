#ifndef ENV_H
# define ENV_H
# include <stdlib.h>
# include <unistd.h>

typedef struct s_env
{
	char			*key;
	char			*value;
	int				exists;
	struct s_env	*next;
	struct s_env	*prev;
}					t_env;

t_env				*add_env_var(char *key, char *value, t_env *prev);
void				addback(t_env *new);
t_env				*last_envar(t_env *env);
t_env				*create_env(char **env);
void				delete_envar(char *key);
t_env				*envar_in(t_env *env, char *key);
t_env				*get_envar(char *key);
char				**get_env(void);
char				*kv_to_str(t_env *env);
void				freenvlist(char **list);

#endif