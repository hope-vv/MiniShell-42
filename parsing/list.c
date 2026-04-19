#include "minishell.h"

void	tokensadd_back(t_token **tokens, t_token *new)
{
	t_token	*current;

	if (!new || !tokens)
		return ;
	if (!*tokens)
	{
		*tokens = new;
		return ;
	}
	current = *tokens;
	while (current->next)
		current = current->next;
	current->next = new;
	new->prev = current;
}

t_token	*tokensnew(char *content, t_token_type type, int flag)
{
	t_token	*new_node;

	new_node = (t_token *)gc_alloc(sizeof(t_token));
	if (!new_node)
		return (NULL);
	new_node->argument = content;
	new_node->type = type;
	new_node->flag = flag;
	new_node->next = NULL;
	new_node->prev = NULL;
	return (new_node);
}

t_token	*get_last(t_token *tokens)
{
	t_token	*curr;

	curr = tokens;
	if (!tokens)
		return (NULL);
	while (curr && curr->next)
		curr = curr->next;
	if (curr)
		return (curr);
	else
		return (NULL);
}

int	ft_lstsize(t_token *tokens)
{
	int		count;
	t_token	*current;

	count = 0;
	current = tokens;
	while (current != NULL)
	{
		count++;
		current = current->next;
	}
	return (count);
}

void	listadd_back(t_list **list, t_list *new)
{
	t_list	*current;

	if (!new || !list)
		return ;
	if (!*list)
	{
		*list = new;
		return ;
	}
	current = *list;
	while (current->next)
		current = current->next;
	current->next = new;
	new->prev = current;
}
