#include "exec.h"

char	*get_signal_message(int signal_number)
{
	if (signal_number == 4)
		return ("Illegal instruction aben 3ami \n");
	if (signal_number == 3)
		return ("Quit aben 3ami \n");
	if (signal_number == 6)
		return ("Aborted aben 3ami \n");
	if (signal_number == 7)
		return ("Bus error aben 3ami \n");
	if (signal_number == 8)
		return ("Floating point exception aben 3ami \n");
	if (signal_number == 9)
		return ("Killed aben 3ami \n");
	if (signal_number == 11)
		return ("Segmentation fault aben 3ami \n");
	if (signal_number == 13)
		return ("Broken pipe aben 3ami \n");
	if (signal_number == 14)
		return ("Alarm clock aben 3ami \n");
	if (signal_number == 15)
		return ("Terminated aben 3ami \n");
	if (signal_number == 24)
		return ("CPU time limit exceeded aben 3ami \n");
	if (signal_number == 25)
		return ("File size limit exceeded aben 3ami \n");
	return (NULL);
}

int	get_exit_status(int exit_status)
{
	int		signal_number;
	char	*signal_message;

	if (WIFSIGNALED(exit_status))
	{
		signal_number = WTERMSIG(exit_status);
		signal_message = get_signal_message(signal_number);
		if (signal_message)
			write(2, signal_message, ft_strlen(signal_message));
		return (128 + signal_number);
	}
	else if (WIFEXITED(exit_status))
		return (WEXITSTATUS(exit_status));
	return (exit_status);
}

int	check_ambg(t_file **file)
{
	t_token	**tokens;
	char	*left;

	tokens = (t_token **)gc_alloc(sizeof(t_token *));
	*tokens = NULL;
	left = ft_strdup((*file)->file);
	while (left)
		left = lexical_analysis(tokens, left, 0);
	if (!*tokens)
		return (1);
	if (ft_lstsize(*tokens) > 1)
		return (1);
	else
		(*file)->file = (*tokens)->argument;
	return (0);
}
