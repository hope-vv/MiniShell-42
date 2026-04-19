#include "builtin.h"
#include "env.h"
#include "exec.h"
#include "minishell.h"
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>

char	**get_envpaths(void)
{
	t_env	*env;
	char	*path;
	char	**paths;

	env = get_envar("PATH");
	if (env == NULL)
	{
		return (NULL);
	}
	path = env->value;
	if (path)
	{
		paths = ft_split(path, ':');
		if (paths && paths[0])
			return (paths);
	}
	return (NULL);
}

char	*addchar(char *text, char c)
{
	char	*res;
	int		i;

	res = gc_alloc(ft_strlen(text) + 2);
	i = 0;
	while (text && text[i])
	{
		res[i] = text[i];
		i++;
	}
	res[i++] = c;
	res[i++] = 0;
	return (res);
}

char	*create_path(char *cmd, char **path, int i)
{
	char	*newpath;

	newpath = NULL;
	if (path && path[i])
		newpath = ft_strdup(path[i]);
	if (newpath == NULL)
		return (NULL);
	newpath = addchar(newpath, '/');
	while (cmd && *cmd)
	{
		newpath = addchar(newpath, *cmd);
		cmd++;
	}
	return (newpath);
}

char	*get_path(char *text, int flag)
{
	char	**paths;
	int		i;
	char	*path;

	paths = get_envpaths();
	if (paths == NULL)
		return (NULL);
	i = 0;
	while (paths[i])
	{
		path = create_path(text, paths, i);
		if (path && ((!flag && access(path, F_OK) == 0) || (flag && access(path,
						X_OK) == 0)))
		{
			return (path);
		}
		i++;
	}
	if (flag)
		return (get_path(text, 0));
	return (NULL);
}
