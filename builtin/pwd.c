#include "builtin.h"
#include <unistd.h>

void	pwd(void)
{
	char	buf[1024];
	char	*echoarr[2];
	int		i;

	i = 0;
	while (i < 1024)
		buf[i++] = 0;
	getcwd(buf, 1024);
	echoarr[0] = buf;
	echoarr[1] = NULL;
	echo(echoarr);
	g_global_var.exit_status = 0;
}
