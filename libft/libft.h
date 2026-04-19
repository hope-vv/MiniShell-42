#ifndef LIBFT_H
# define LIBFT_H

# include <stdio.h>

size_t	ft_strlcpy(char *dest, char *src, size_t len);
int		ft_strlen(char *str);
int		ft_strncmp(char *s1, char *s2, size_t n);
char	*ft_strdup(char *src);
char	*ft_strjoin(char *s1, char *s2);
char	*ft_strcat(char *s1, char *s2);
char	*ft_itoa(int n);

#endif