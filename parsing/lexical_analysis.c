#include "minishell.h"

int	get_last_token_n(t_token *tokens)
{
	t_token	*curr;
	int		l;

	l = 7;
	curr = tokens;
	while (curr && curr->next)
		curr = curr->next;
	if (curr)
		l = curr->type;
	return (l);
}

char	*token_get(t_token **tokens, char *new, char *str, t_alloc *args)
{
	int		last_token;
	char	*new_left;
	t_save	*save;
	char	*neww;

	last_token = get_last_token_n(*tokens);
	if (!is_last_redirection(last_token))
		new = final_expand(new, args->start);
	new_left = NULL;
	if (str[args->end + 1])
		new_left = copy_left(str, args->end + 1);
	else
		new_left = NULL;
	if (new_left && (*new_left == '\'' || *new_left == '\"'))
	{
		save = (t_save *)gc_alloc(sizeof(t_save));
		neww = handle_quote(new, new_left, &save, args->start);
		return (left_quote(tokens, save, neww));
	}
	else
	{
		last(tokens, new);
		return (new_left);
	}
	return (NULL);
}

char	*exit_token(char *str, int i, t_token **tokens)
{
	char			*left;
	char			*new;
	t_token			*current_token;
	t_token_type	type;

	left = NULL;
	new = copy_str(str, i, i + 2);
	if (str[i + 2])
		left = copy_left(str, i + 2);
	else
		left = NULL;
	type = assign_type(new, get_last(*tokens));
	current_token = tokensnew(new, type, 0);
	tokensadd_back(tokens, current_token);
	return (left);
}

char	*left_token(char *str, t_token **tokens, int i, int code)
{
	int		start;
	char	*new;
	int		end;
	t_alloc	*args;

	args = gc_alloc(sizeof(t_alloc));
	start = i;
	while (str[i] && str[i] != ' ' && str[i] != '\'' && str[i] != '\"'
		&& str[i] != '<' && str[i] != '>' && str[i] != '|')
		i++;
	end = i - 1;
	i++;
	new = copy_str(str, start, end);
	init_args(code, end, 0, args);
	return (token_get(tokens, new, str, args));
}

char	*lexical_analysis(t_token **tokens, char *str, int code)
{
	int		i;
	char	*new_str;

	i = 0;
	while (str[i] && is_space(str[i]))
		i++;
	while (str[i])
	{
		if (str[i] == '\'')
		{
			new_str = copy_left(str, i);
			return (is_quote(new_str, tokens, '\'', code));
		}
		else if (str[i] == '\"')
		{
			new_str = copy_left(str, i);
			return (is_quote(new_str, tokens, '\"', code));
		}
		else if (str[i] == '<' || str[i] == '>' || str[i] == '|')
			return (check_split(str, tokens, i));
		else
			return (left_token(str, tokens, i, code));
	}
	return (NULL);
}
