#include "minishell.h"

t_token	*remove_pipe_node(t_token *curr, t_token **prev, t_token **start)
{
	if (*prev)
	{
		(*prev)->next = curr->next;
	}
	else
	{
		*start = curr->next;
	}
	return (curr->next);
}

t_count	*count_args(t_token *tokens)
{
	t_token	*curr;
	t_count	*count;
	t_token	*last;
	int		j;

	j = 0;
	count = (t_count *)gc_alloc(sizeof(t_count));
	curr = tokens;
	while (curr)
	{
		if (curr && curr->type == PIPE)
			j++;
		curr = curr->next;
	}
	last = get_last(tokens);
	if (!last)
		return (NULL);
	if (last->type != PIPE)
		j++;
	count->count = j;
	count->size = (int *)gc_alloc(sizeof(int) * j);
	count->delem = (int *)gc_alloc(sizeof(int) * j);
	j = 0;
	get_size_args(tokens, count, j);
	return (count);
}

static void	init_file_des(t_list *list)
{
	t_list	*curr;
	t_file	*file;

	curr = list;
	while (curr)
	{
		file = curr->file;
		while (file)
		{
			file->fd = -1;
			file = file->next;
		}
		curr = curr->next;
	}
}

t_list	*repeat_cmd(char *cmd, t_list **list)
{
	t_count	*count;
	t_token	**tokens;
	t_token	*start;
	char	*left_str;

	if (syntax(cmd))
		return (NULL);
	list = (t_list **)gc_alloc(sizeof(t_list *));
	*list = NULL;
	tokens = (t_token **)gc_alloc(sizeof(t_token *));
	*tokens = NULL;
	left_str = ft_strdup(cmd);
	while (left_str)
		left_str = lexical_analysis(tokens, left_str, 0);
	if (!*tokens)
		return (NULL);
	g_global_var.exit_status = 0;
	count = count_args(*tokens);
	start = delete_pipes(*tokens);
	if (!start)
		return (NULL);
	init_file_des((final_tokens(list, start, count), *list));
	g_global_var.stop = 0;
	here_doc(*list);
	return (*list);
}
