#include "minishell.h"

char	*lexical_last(char *str, t_token **tokens)
{
	int		start;
	int		i;
	int		end;
	char	*take;
	char	*left;

	i = 0;
	while (str[i] == ' ')
		i++;
	if (!str[i])
		return (NULL);
	start = i;
	while (str[i] && str[i] != ' ')
		i++;
	end = i - 1;
	take = copy_str(str, start, end);
	left = copy_left(str, i);
	handle_last(tokens, take);
	if (!left)
		return (NULL);
	return (left);
}

void	last(t_token **tokens, char *str)
{
	if (!str)
		return ;
	while (str)
	{
		str = lexical_last(str, tokens);
		if (!str)
			return ;
	}
}

int	is_last_redirection(int last)
{
	if (!last)
	{
		return (0);
	}
	if (last && (last == HERE_DOC || last == APPEND || last == REDIRECT_IN
			|| last == REDIRECT_OUT))
		return (1);
	return (0);
}

char	*get_last_token(t_token *tokens)
{
	t_token	*curr;
	char	*l;

	l = NULL;
	curr = tokens;
	while (curr && curr->next)
		curr = curr->next;
	if (curr)
		l = curr->argument;
	return (l);
}

char	*left_quote(t_token **tokens, t_save *save, char *new)
{
	char			*left;
	t_token			*current_token;
	t_token_type	type;

	left = NULL;
	type = assign_type(new, get_last(*tokens));
	current_token = tokensnew(new, type, 0);
	tokensadd_back(tokens, current_token);
	left = save->save;
	return (left);
}
