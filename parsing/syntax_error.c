#include "minishell.h"

int	is_pipe_(t_token *token)
{
	return (token && token->argument && ft_strncmp(token->argument, "|",
			1) == 0 && token->type == PIPE);
}

char	*adjacent_char_null(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if ((str[i + 1] && str[i] == '<' && str[i + 1] == '>') || (str[i] == '>'
				&& !str[i + 1]) || (str[i] == '<' && !str[i + 1]))
			return ("newline");
		else if (!str[i + 1] && str[i] == '|')
			return ("|");
		i++;
	}
	return (NULL);
}

static int	pipe_error(t_token *curr)
{
	if (!ft_strncmp(curr->argument, "<", 1) || !ft_strncmp(curr->argument, ">",
			1) || !ft_strncmp(curr->argument, "<<", 2)
		|| !ft_strncmp(curr->argument, ">>", 2))
		return (1);
	return (0);
}

static int	check_and(t_token *curr, t_token *nextt)
{
	if (is_pipe_(curr) && !ft_strncmp(nextt->argument, "&&", 2))
		return (1);
	return (0);
}

char	*error_token(t_token *tokens)
{
	t_token	*curr;

	curr = tokens;
	if (semi_col(tokens))
		return (semi_col(tokens));
	while (curr)
	{
		if (is_same_adjacent(curr, curr->next))
			return (is_same_adjacent(curr, curr->next));
		else if (curr->next && check_and(curr, curr->next))
			return (curr->next->argument);
		else if (curr && curr->next && is_pipe_(curr->next) && pipe_error(curr))
			return (curr->next->argument);
		else if (curr && check_red(curr->argument) && !curr->flag)
			return (check_red(curr->argument));
		else if (is_pipe_(curr) && curr->next && curr && is_pipe_(curr->next))
			return (curr->next->argument);
		else if (curr && !curr->next && adjacent_char_null(curr->argument)
			&& !curr->flag)
			return (adjacent_char_null(curr->argument));
		curr = curr->next;
	}
	return (NULL);
}
