#include "minishell.h"

static int	is_dollar(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (str[i] && str[i + 1] && str[i] == '$' && str[i + 1] != ' ')
			return (1);
		i++;
	}
	return (0);
}

char	*expand_token(char *str, t_save **tokens, char *final)
{
	int		i;
	char	*envr;
	int		end;
	char	*before;
	char	*left;

	envr = NULL;
	left = NULL;
	i = 0;
	while (str[i] && str[i] != '$')
		i++;
	before = copy_begin(str, i);
	if (str[i] && str[i] == '$')
		envr = expand_token_1(str, &i, &end);
	else
		end = i;
	final = ft_strcat(before, envr);
	(*tokens)->save = ft_strcat((*tokens)->save, final);
	left = copy_left(str, end);
	return (left);
}

static void	str_expanded(t_save **tokens, char *str)
{
	(*tokens)->save = ft_strcat((*tokens)->save, str);
}

char	*final_expand(char *str, int code)
{
	t_save	*tokens;
	char	*final;

	if (code == 1)
		return (str);
	tokens = (t_save *)gc_alloc(sizeof(t_save));
	tokens->save = NULL;
	final = NULL;
	while (str)
	{
		if (is_dollar(str))
			str = expand_token(str, &tokens, final);
		else
		{
			str_expanded(&tokens, str);
			return (tokens->save);
		}
	}
	return (str);
}
