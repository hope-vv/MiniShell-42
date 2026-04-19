#include "minishell.h"
#include <signal.h>
#include <string.h>

t_global	g_global_var;

void	handle_signal(int sig)
{
	(void)sig;
	g_global_var.exit_status = 130;
	write(1, "\n", 1);
	rl_on_new_line();
	rl_replace_line("", 0);
	rl_redisplay();
}

void	signals(void)
{
	g_global_var.i = 0;
	signal(SIGINT, handle_signal);
	signal(SIGQUIT, SIG_IGN);
}

void	call_name(void)
{
	printf("[H[2J[3J%s  %s  ██╗░░░██╗░█████╗░███╗░░██╗░██████╗░\n",
		"██╗░░░██╗██╗███╗░░██╗", "░█████╗░███╗░░██╗██████╗░");
	printf("%s  %s  ╚██╗░██╔╝██╔══██╗████╗░██║██╔════╝░\n",
		"╚██╗░██╔╝██║████╗░██║", "██╔══██╗████╗░██║██╔══██╗");
	printf("%s  %s  ░╚████╔╝░███████║██╔██╗██║██║░░██╗░\n",
		"░╚████╔╝░██║██╔██╗██║", "███████║██╔██╗██║██║░░██║");
	printf("%s  %s  ░░╚██╔╝░░██╔══██║██║╚████║██║░░╚██╗\n",
		"░░╚██╔╝░░██║██║╚████║", "██╔══██║██║╚████║██║░░██║");
	printf("%s  %s  ░░░██║░░░██║░░██║██║░╚███║╚██████╔╝\n",
		"░░░██║░░░██║██║░╚███║", "██║░░██║██║░╚███║██████╔╝");
	printf("%s  %s  ░░░╚═╝░░░╚═╝░░╚═╝╚═╝░░╚══╝░╚═════╝░\n",
		"░░░╚═╝░░░╚═╝╚═╝░░╚══╝", "╚═╝░░╚═╝╚═╝░░╚══╝╚═════╝░");
}

void	final(void)
{
	int	status;

	status = g_global_var.exit_status;
	printf("exit\n");
	exit((gc_clean(), free(g_global_var.garbage), status));
}

int	main(int argc, char **argv, char **env)
{
	char	*str;
	t_list	*list;

	(void)argc;
	(void)argv;
	call_name();
	list = NULL;
	initiale_env(env);
	while (1)
	{
		signals();
		str = readline("minishell$ ");
		if (!str)
			final();
		if (is_empty(str) == 0)
			add_history(str);
		list = repeat_cmd(str, &list);
		if (!g_global_var.stop)
			ft_exec(list);
		free(str);
		unlink_files();
	}
	return (0);
}
