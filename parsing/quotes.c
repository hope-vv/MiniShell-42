#include "minishell.h"

void	add_to_quotes(char *new, char c, t_token **save)
{
	t_token	*curr;

	if (c == '\'')
		curr = tokensnew(new, SINGLE_QUOTED, 1);
	else if (c == '\"')
		curr = tokensnew(new, DOUBLE_QUOTED, 1);
	tokensadd_back(save, curr);
}

void	add_to_general(char *new, int code, char c, t_token **save)
{
	t_token	*curr;

	new = final_expand(new, code);
	if (c == '\'')
		curr = tokensnew(new, SINGLE_QUOTED, 1);
	else if (c == '\"')
		curr = tokensnew(new, DOUBLE_QUOTED, 1);
	tokensadd_back(save, curr);
}

char	*general_tokens(char *str, int *i, t_save **save_str)
{
	int		start;
	int		end;
	char	*new;

	start = *i;
	while (str[*i] && str[*i] != '\'' && str[*i] != '\"' && str[*i] != ' '
		&& str[*i] != '|' && str[*i] != '>' && str[*i] != '<')
		(*i)++;
	end = *i - 1;
	new = copy_str(str, start, end);
	(*save_str)->save = new;
	return (copy_left(str, *i));
}

char	*single_quote(char *str, char c, t_token **save, int code)
{
	int		i;
	char	*left;
	t_save	*save_str;

	i = 0;
	save_str = gc_alloc(sizeof(t_save));
	while (str[i])
	{
		if (str[i] == ' ')
			return (str);
		if (str[i] && (str[i] == '\"' || str[i] == '\''))
		{
			left = double_single(str, &i, code, str[i]);
			add_to_quotes(left, c, save);
		}
		if (str[i] && (str[i] == '>' || str[i] == '<'))
			return (copy_left(str, i));
		else
		{
			left = general_tokens(str, &i, &save_str);
			add_to_general(save_str->save, code, c, save);
			return (left);
		}
	}
	return (NULL);
}

char	*is_quote(char *left, t_token **tokens, char c, int code)
{
	char	*token_str;
	t_token	**save;

	save = (t_token **)gc_alloc(sizeof(t_token *));
	*save = NULL;
	while (left)
	{
		left = single_quote(left, c, save, code);
		if (*left == ' ' || *left == '\0' || *left == '<' || *left == '>'
			|| *left == '|')
		{
			token_str = concat_list(save);
			add_token(tokens, token_str, c);
			if (*left == ' ' || *left == '<' || *left == '>' || *left == '|')
				return (left);
			if (*left == '\0')
				return (NULL);
		}
	}
	token_str = concat_list(save);
	add_token(tokens, token_str, c);
	return (left);
}
