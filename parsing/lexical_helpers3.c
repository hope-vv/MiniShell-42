#include "minishell.h"

t_token_type	check_redirection_1(char *str, char c, int *end, int start)
{
	t_token_type	type;

	type = OTHER;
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
		*end = start + 1;
	}
	return (type);
}

char	*check_redirection(char *str, t_token **tokens, char c, int i)
{
	int				start;
	int				end;
	char			*new;
	t_token			*current;
	t_token_type	type;

	start = i;
	i++;
	type = check_redirection_1(str, c, &end, start);
	if (end == 2)
		new = copy_str(str, start, start + 1);
	else
		new = copy_char(c);
	current = tokensnew(new, type, 0);
	tokensadd_back(tokens, current);
	if (str[end])
		return (copy_left(str, end));
	return (NULL);
}

char	*check_split(char *str, t_token **tokens, int i)
{
	char	*left;
	char	*new_str;
	int		j;

	j = 0;
	new_str = NULL;
	left = NULL;
	if (str[i] && str[i] == '<')
	{
		new_str = copy_left(str, i);
		left = check_redirection(new_str, tokens, '<', j);
	}
	else if (str[i] && str[i] == '>')
	{
		new_str = copy_left(str, i);
		left = check_redirection(new_str, tokens, '>', j);
	}
	else if (str[i] && str[i] == '|')
	{
		new_str = copy_left(str, i);
		left = check_pipe(new_str, tokens);
	}
	return (left);
}

int	is_exit(char *str, int i)
{
	char	*new;

	new = copy_left(str, i);
	i = 0;
	while (new[i])
	{
		if (new[i] && new[i + 1] && new[i] == '$' && new[i + 1] == '?')
			i = i + 2;
		if (new[i] && new[i] != ' ')
			return (0);
		else
			return (1);
	}
	return (0);
}

void	handle_last(t_token **tokens, char *new)
{
	t_token			*current_token;
	t_token_type	type;

	type = assign_type(new, get_last(*tokens));
	current_token = tokensnew(new, type, 0);
	tokensadd_back(tokens, current_token);
}
