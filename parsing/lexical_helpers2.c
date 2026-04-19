#include "minishell.h"

t_token_type	assign_type(char *new, t_token *token)
{
	t_token_type	type;

	(void)token;
	if (ft_strncmp(new, "<<", 2) == 0)
		type = HERE_DOC;
	else if (ft_strncmp(new, ">>", 2) == 0)
		type = APPEND;
	else if (ft_strncmp(new, ">", 1) == 0)
		type = REDIRECT_OUT;
	else if (ft_strncmp(new, "<", 1) == 0)
		type = REDIRECT_IN;
	else if (ft_strncmp(new, "|", 1) == 0)
		type = PIPE;
	else
		type = ARG;
	return (type);
}

void	init_args(int start, int end, int alloc, t_alloc *args)
{
	args->start = start;
	args->alloc = alloc;
	args->end = end;
}

int	is_redir(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (str[i] == '<' || str[i] == '>')
			return (-1);
		i++;
	}
	return (0);
}

char	*check_pipe(char *str, t_token **tokens)
{
	char			*left;
	int				end;
	char			*new;
	t_token			*current;
	t_token_type	type;

	end = 1;
	new = copy_char('|');
	type = PIPE;
	current = tokensnew(new, type, 0);
	tokensadd_back(tokens, current);
	if (str[end])
		left = copy_left(str, end);
	else
		return (NULL);
	return (left);
}

t_token_type	get_redirection_type(char *str, char c, int *end)
{
	t_token_type	type;

	if (str[1] && str[1] == c)
	{
		if (c == '<')
			type = HERE_DOC;
		else if (c == '>')
			type = APPEND;
		*end = 2;
	}
	else
	{
		if (c == '<')
			type = REDIRECT_IN;
		else if (c == '>')
			type = REDIRECT_OUT;
		*end = 1;
	}
	return (type);
}
