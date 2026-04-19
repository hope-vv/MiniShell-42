#include "minishell.h"

char	*handle_quote(char *before, char *str, t_save **save, int code)
{
	t_token	**tokens;
	int		i;

	i = 0;
	(*save)->save = NULL;
	tokens = gc_alloc(sizeof(t_token *));
	while (str[i])
	{
		if (str[i] == '\"')
		{
			(*save)->save = is_quote(str, tokens, '\"', code);
			return (ft_strcat(before, (*tokens)->argument));
		}
		if (str[i] == '\'')
		{
			(*save)->save = is_quote(str, tokens, '\'', code);
			return (ft_strcat(before, (*tokens)->argument));
		}
		else
			i++;
	}
	return (str);
}

void	add_token(t_token **tokens, char *token_str, char c)
{
	t_token	*curr;

	if (c == '\'')
		curr = tokensnew(token_str, SINGLE_QUOTED, 1);
	else if (c == '\"')
		curr = tokensnew(token_str, DOUBLE_QUOTED, 1);
	else
		return ;
	tokensadd_back(tokens, curr);
}

char	*concat_list(t_token **save)
{
	char	*token_str;
	int		size;
	int		j;
	char	*tmp;

	if (!*save)
		return (NULL);
	token_str = gc_alloc(1);
	size = ft_lstsize(*save);
	j = 0;
	token_str[0] = '\0';
	while (j < size)
	{
		tmp = ft_strdup((*save)->argument);
		token_str = ft_strcat(token_str, tmp);
		*save = (*save)->next;
		j++;
	}
	return (token_str);
}

char	*single_quotes(char *str, int *i)
{
	char	*new;
	int		start;
	int		end;

	(*i)++;
	start = *i;
	while (str[*i] && str[*i] != '\'')
		(*i)++;
	end = *i - 1;
	new = copy_str(str, start, end);
	(*i)++;
	return (new);
}

char	*double_quotes(char *str, int *i)
{
	char	*new;
	int		start;
	int		end;

	(*i)++;
	start = *i;
	new = NULL;
	while (str[*i] && str[*i] != '\"')
		(*i)++;
	end = *i - 1;
	new = copy_str(str, start, end);
	(*i)++;
	return (new);
}
