#include "builtin.h"
#include "libft_aghlimi.h"

int	is_n(char *text)
{
	int	i;

	if (text)
	{
		if (ft_strcmp(text, "-n") == 0)
		{
			return (0);
		}
		if (text[0] == '-')
		{
			i = 1;
			while (text[i] == 'n')
				i++;
			if (text[i] == 0)
			{
				return (0);
			}
		}
	}
	return (1);
}

void	echo(char **list)
{
	int	i;
	int	no_nl;

	i = 0;
	no_nl = 0;
	while (list && list[i] && is_n(list[i]) == 0)
	{
		no_nl = 1;
		i++;
	}
	while (list && list[i])
	{
		write(1, list[i], ft_strlen(list[i]));
		if (list[++i])
			write(1, " ", 1);
	}
	if (!no_nl)
		write(1, "\n", 1);
	g_global_var.exit_status = 0;
}
