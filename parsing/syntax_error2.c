#include "minishell.h"

int	check_odd_quotes(char *cmd)
{
	int		i;
	char	quote_type;

	if (!cmd)
		return (1);
	i = 0;
	while (cmd[i])
	{
		if (cmd[i] == '\'' || cmd[i] == '\"')
		{
			quote_type = cmd[i];
			i++;
			while (cmd[i] && cmd[i] != quote_type)
				i++;
			if (cmd[i] != quote_type)
				return (1);
		}
		if (cmd[i])
			i++;
	}
	return (0);
}

int	count_heredoc(t_token *tokens)
{
	t_token	*curr;
	int		count;

	count = 0;
	curr = tokens;
	while (curr)
	{
		if (!ft_strncmp(curr->argument, "<<", 2))
			count++;
		curr = curr->next;
	}
	if (count > 16)
		return (1);
	return (0);
}

static int	write_error(t_token *syntax_error)
{
	char	*error;

	if (count_heredoc(syntax_error))
	{
		printf("maximum here-document count exceeded\n");
		g_global_var.exit_status = 2;
		return (1);
	}
	error = error_token(syntax_error);
	if (error)
	{
		print_error(error);
		g_global_var.exit_status = 2;
		return (1);
	}
	return (0);
}

int	syntax(char *cmd)
{
	t_token	**syntax_error;
	char	*left_error;

	if (check_odd_quotes(cmd))
	{
		print_error("quotes");
		g_global_var.exit_status = 2;
		return (1);
	}
	syntax_error = (t_token **)gc_alloc(sizeof(t_token *));
	*syntax_error = NULL;
	left_error = ft_strdup(cmd);
	while (left_error)
		left_error = lexical_analysis(syntax_error, left_error, 1);
	if (!*syntax_error)
		return (1);
	if (write_error(*syntax_error))
		return (1);
	return (0);
}
