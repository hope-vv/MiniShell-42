#include "minishell.h"

int	is_same(t_token *token, char *str)
{
	if (token && token->argument && !ft_strncmp(token->argument, str,
			ft_strlen(str)))
		return (1);
	return (0);
}

void	print_error(char *str)
{
	printf("bash: syntax error near unexpected token '%s'\n", str);
	return ;
}

char	*semi_col(t_token *tokens)
{
	t_token	*curr;

	curr = tokens;
	if (!ft_strncmp(curr->argument, "&", 1) && !curr->flag)
		return ("&");
	else if (!ft_strncmp(curr->argument, ";", 1) && !curr->flag)
		return (";");
	else if (!ft_strncmp(curr->argument, "|", 1) && curr->type == PIPE)
		return ("|");
	while (curr)
	{
		if (curr && curr->next && is_pipe_(curr)
			&& !ft_strncmp(curr->next->argument, ";", 1) && !curr->next->flag)
			return (curr->next->argument);
		curr = curr->next;
	}
	return (NULL);
}

static int	check_same(t_token *curr, char *s1, char *s2, char *s3)
{
	if (is_same(curr, s1) || is_same(curr, s2) || is_same(curr, s3))
		return (1);
	return (0);
}

char	*is_same_adjacent(t_token *curr, t_token *next)
{
	if (curr && next && (check_same(curr, "<", ">", "<<") || is_same(curr,
				">>")) && is_same(next, "<"))
		return ("<");
	if (curr && next && (check_same(curr, "<", ">", "<<") || is_same(curr,
				">>")) && is_same(next, ">"))
		return (">");
	if (curr && next && (check_same(curr, "<", ">", "<<") || is_same(curr,
				">>")) && is_same(next, ">>"))
		return (">>");
	if (curr && next && (check_same(curr, "<", ">", "<<") || is_same(curr,
				">>")) && is_same(next, "<<"))
		return ("<<");
	return (NULL);
}
