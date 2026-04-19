#include "minishell.h"

t_list	*listnew(char **content, t_file *file)
{
	t_list	*new_node;

	new_node = (t_list *)gc_alloc(sizeof(t_list));
	if (!new_node)
		return (NULL);
	new_node->argument = content;
	new_node->file = file;
	new_node->next = NULL;
	new_node->prev = NULL;
	return (new_node);
}

void	fileadd_back(t_file **file, t_file *new)
{
	t_file	*current;

	if (!new || !file)
		return ;
	if (!*file)
	{
		*file = new;
		return ;
	}
	current = *file;
	while (current->next)
		current = current->next;
	current->next = new;
	new->prev = current;
}

t_file	*filenew(char *content, t_token_type type)
{
	t_file	*new_node;

	new_node = (t_file *)gc_alloc(sizeof(t_file));
	if (!new_node)
		return (NULL);
	new_node->file = content;
	new_node->type = type;
	new_node->next = NULL;
	new_node->prev = NULL;
	return (new_node);
}

void	envsadd_back(t_env **tokens, t_env *new)
{
	t_env	*current;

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

t_env	*envsnew(char *key_str, char *value_str)
{
	t_env	*new_node;

	new_node = (t_env *)gc_alloc(sizeof(t_env));
	if (!new_node)
		return (NULL);
	new_node->key = key_str;
	new_node->value = value_str;
	new_node->exists = 1;
	new_node->next = NULL;
	new_node->prev = NULL;
	return (new_node);
}
