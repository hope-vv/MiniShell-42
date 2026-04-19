#include "minishell.h"

static int	is_delemiter_(char *str, int type)
{
	if ((!ft_strncmp(str, "<", 1) && type == REDIRECT_IN) || (!ft_strncmp(str,
				">", 1) && type == REDIRECT_OUT) || (!ft_strncmp(str, ">>", 2)
			&& type == APPEND) || (!ft_strncmp(str, "<<", 2)
			&& type == HERE_DOC))
		return (1);
	return (0);
}

t_token_type	what_type(char *new)
{
	t_token_type	type;

	type = OTHER;
	if (!new)
		return (type);
	if (ft_strncmp(new, "<<", 2) == 0)
		type = HERE_DOC;
	else if (ft_strncmp(new, ">>", 2) == 0)
		type = APPEND;
	else if (ft_strncmp(new, ">", 1) == 0)
		type = REDIRECT_OUT;
	else if (ft_strncmp(new, "<", 1) == 0)
		type = REDIRECT_IN;
	return (type);
}

int	get_file(t_token **new_token, t_file **file)
{
	if (is_delemiter_((*new_token)->argument, (*new_token)->type)
		&& (*new_token)->next)
	{
		init_file((*new_token)->argument, (*new_token)->next->argument, file);
		*new_token = (*new_token)->next;
		return (1);
	}
	return (0);
}

t_token	*get_str(int size, t_token *new_token, t_list **list, int size_delm)
{
	int		i;
	char	**str;
	t_file	*file;
	int		j;

	i = 0;
	j = 0;
	str = (char **)gc_alloc(sizeof(char *) * (size + 1));
	file = (t_file *)gc_alloc(sizeof(t_file));
	file = NULL;
	while (new_token && i < (size_delm + size))
	{
		if (get_file(&new_token, &file))
			i++;
		else
		{
			str[j] = ft_strdup(new_token->argument);
			j++;
		}
		i++;
		new_token = new_token->next;
	}
	str[j] = NULL;
	get_list(list, str, file);
	return (new_token);
}

void	final_tokens(t_list **list, t_token *tokens, t_count *count)
{
	int		out;
	int		i;
	int		*size;
	int		*size_delm;
	t_token	*new_token;

	i = 0;
	out = count->count;
	size = count->size;
	size_delm = count->delem;
	new_token = tokens;
	if (!tokens)
		return ;
	while (i < out)
	{
		if (!new_token)
			return ;
		new_token = get_str(size[i], new_token, list, size_delm[i]);
		i++;
	}
}
