#include "builtin.h"

void	my_exit(int code);

int	is_valid(char *text)
{
	int	i;

	i = 0;
	while (text[i] && text[i] >= 9 && text[i] <= 13)
		i++;
	if (text[i] == '-' || text[i] == '+')
		i++;
	while (text[i] && text[i] >= '0' && text[i] <= '9')
		i++;
	while (text[i] && text[i] >= 9 && text[i] <= 13)
		i++;
	return (text[i] == 0);
}

void	ft_exit(char **list)
{
	write(2, "exit\n", 5);
	if (list && list[0])
	{
		if (is_valid(list[0]) == 1)
		{
			if (list[1])
			{
				write(2, "exit: too many arguments\n", 26);
				g_global_var.exit_status = 1;
			}
			else
			{
				my_exit(ft_atoi(list[0]));
			}
		}
		else
		{
			write(2, "exit:numeric argument required\n", 32);
			my_exit(2);
		}
	}
	else
	{
		my_exit(0);
	}
}
