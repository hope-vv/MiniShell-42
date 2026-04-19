#include "minishell.h"

int	is_file(char *str)
{
	if (!str)
		return (0);
	if (!ft_strncmp(str, "<", 1) || !ft_strncmp(str, ">", 1) || !ft_strncmp(str,
			">>", 2))
		return (1);
	return (0);
}

t_file	*get_str_file(void)
{
	t_file	*file;

	file = (t_file *)gc_alloc(sizeof(t_file));
	file = NULL;
	return (file);
}

void	get_list(t_list **list, char **str, t_file *file)
{
	t_list	*new_list;

	new_list = listnew(str, file);
	listadd_back(list, new_list);
}

char	*double_single(char *str, int *i, int code, char c)
{
	char	*left;

	left = NULL;
	if (str[*i] && str[*i] == '\"')
		left = double_quotes(str, i);
	else if (str[*i] && str[*i] == '\'')
		left = single_quotes(str, i);
	if (c == '\"')
		left = final_expand(left, code);
	return (left);
}

void	init_file(char *first, char *second, t_file **file)
{
	t_token_type	type;
	t_file			*new_file;

	if (!first || !second)
		return ;
	type = what_type(first);
	new_file = filenew(second, type);
	if (!ft_strncmp(first, "<<", 2))
		new_file->delm = second;
	fileadd_back(file, new_file);
}
