#ifndef LIBFT_AGHLIMI_H
# define LIBFT_AGHLIMI_H

# include "minishell.h"
# include <stdlib.h>

int		ft_strcmp(char *s1, char *s2);
char	*ft_strchr(char *txt, char c);
int		strlen_char(char *text, char c);
char	*substr_char(char *text, char c);
void	ft_putstr(char *text);
char	**ft_split(char const *s, char c);
char	*ft_substr(char const *s, unsigned int start, size_t len);
void	freesplit(char **list);
void	*ft_calloc(size_t count, size_t size);
int		ft_atoi(const char *str);
char	*substr_char(char *text, char c);
char	*ft_strchr(char *txt, char c);
void	ft_putstr(char *text);
void	*ft_calloc(size_t count, size_t size);
char	*ft_substr(char const *s, unsigned int start, size_t len);
int		ft_atoi(const char *str);

#endif