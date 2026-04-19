#include "minishell.h"

int	is_delemiter__(t_token_type type)
{
	if (type == REDIRECT_IN || type == REDIRECT_OUT
		|| type == APPEND || type == HERE_DOC)
		return (1);
	return (0);
}

static void	calculate_command_size(t_token **curr, int *delm, int *i)
{
	if (*curr && is_delemiter__((*curr)->type))
	{
		(*delm)++;
		*curr = (*curr)->next;
		if (*curr && !is_delemiter__((*curr)->type))
			(*delm)++;
	}
	else
	{
		(*i)++;
	}
}

void	get_size_args(t_token *tokens, t_count *count, int j)
{
	t_token	*curr;
	int		i;
	int		delm;

	curr = tokens;
	while (curr)
	{
		i = 0;
		delm = 0;
		while (curr)
		{
			if (curr && curr->type == PIPE)
				break ;
			calculate_command_size(&curr, &delm, &i);
			if (curr)
				curr = curr->next;
		}
		count->size[j] = i;
		count->delem[j] = delm;
		if (curr && curr->type == PIPE)
		{
			j++;
			curr = curr->next;
		}
	}
}

int	is_pipe(t_token *token)
{
	return (token && token->argument
		&& !ft_strncmp(token->argument, "|", 1) && token->type == PIPE);
}

t_token	*delete_pipes(t_token *tokens)
{
	t_token	*curr;
	t_token	*prev;
	t_token	*start;

	curr = tokens;
	prev = NULL;
	start = NULL;
	while (curr)
	{
		if (is_pipe(curr))
			curr = remove_pipe_node(curr, &prev, &start);
		else
		{
			if (!prev)
				start = curr;
			prev = curr;
			curr = curr->next;
		}
	}
	if (prev)
		prev->next = NULL;
	return (start);
}
