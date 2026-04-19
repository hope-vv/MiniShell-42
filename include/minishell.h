#ifndef MINISHELL_H
# define MINISHELL_H

# include "builtin.h"
# include "libft.h"
# include "libft_aghlimi.h"
# include <ctype.h>
# include <fcntl.h>
# include <readline/history.h>
# include <readline/readline.h>
# include <signal.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <sys/types.h>
# include <sys/wait.h>
# include <unistd.h>

typedef enum s_token_name
{
	ARG,
	COMMAND,
	PIPE,
	REDIRECT_IN,
	REDIRECT_OUT,
	HERE_DOC,
	APPEND,
	SINGLE_QUOTED,
	DOUBLE_QUOTED,
	OTHER,
}						t_token_type;

typedef struct s_collector
{
	void				*memory;
	struct s_collector	*next;
}						t_collector;

typedef struct s_global
{
	int					exit_status;
	int					i;
	int					in;
	pid_t				pid;
	int					out;
	t_env				*env;
	t_collector			*garbage;
	t_collector			*files;
	int					stop;
}						t_global;

extern t_global			g_global_var;

typedef struct s_save
{
	char				*save;
}						t_save;

typedef struct s_alloc
{
	int					start;
	int					end;
	int					alloc;
}						t_alloc;

typedef struct s_count
{
	int					*size;
	int					*delem;
	int					count;
}						t_count;

typedef struct s_token
{
	char				*save;
	char				*argument;
	int					type;
	int					flag;
	int					code;
	struct s_token		*next;
	struct s_token		*prev;

}						t_token;

typedef struct s_file
{
	int					type;
	int					fd;
	int					sig_c;
	char				*file;
	char				*delm;
	struct s_file		*next;
	struct s_file		*prev;
}						t_file;

typedef struct s_list
{
	char				**argument;
	t_file				*file;
	struct s_list		*next;
	struct s_list		*prev;
}						t_list;

/* ............ parsing.c ............ */
void					final_tokens(t_list **list, t_token *tokens,
							t_count *count);
t_list					*repeat_cmd(char *cmd, t_list **list);
t_token					*remove_pipe_node(t_token *curr, t_token **prev,
							t_token **start);
t_token_type			what_type(char *new);

/* ............ parsing_helpers1.c.c ............ */
t_count					*count_args(t_token *tokens);
t_token					*delete_pipes(t_token *tokens);
void					get_size_args(t_token *tokens, t_count *count, int j);
int						is_delemiter(char *str);
int						is_file(char *str);
void					init_file(char *first, char *second, t_file **file);
t_token					*get_str(int size, t_token *tokens, t_list **list,
							int size_delm);
void					get_list(t_list **list, char **str, t_file *file);
char					*double_single(char *str, int *i, int code, char c);

/* ............ lexical_analysis.c ............ */
t_token_type			assign_type(char *new, t_token *token);
void					init_args(int start, int end, int alloc, t_alloc *args);
int						is_redir(char *str);
char					*check_redirection(char *str, t_token **tokens, char c,
							int i);
char					*check_pipe(char *str, t_token **tokens);
char					*check_split(char *str, t_token **tokens, int i);
int						is_exit(char *str, int i);
void					handle_last(t_token **tokens, char *new);
char					*lexical_last(char *str, t_token **tokens);
void					last(t_token **tokens, char *str);
int						is_last_redirection(int last);
// int						is_last_redirection(t_token *last);
// int	is_last_redirection(char *str);
char					*get_last_token(t_token *tokens);
char					*left_quote(t_token **tokens, t_save *save, char *new);
// char			*left_quote(t_token **tokens, t_save *save, char *new);
char					*token_get(t_token **tokens, char *new, char *str,
							t_alloc *args);
char					*left_token(char *str, t_token **tokens, int i,
							int code);
char					*lexical_analysis(t_token **tokens, char *str,
							int code);

/* ............ lexical_helpers.c ............ */
int						is_space(char c);
char					*copy_str(char *src, int start, int end);
char					*copy_char(char src);
char					*copy_left(char *src, int start);

/* ............ list.c ............ */
void					tokensadd_back(t_token **tokens, t_token *new);
t_token					*tokensnew(char *content, t_token_type type, int flag);
t_token					*get_last(t_token *tokens);
int						ft_lstsize(t_token *tokens);
void					listadd_back(t_list **list, t_list *new);
t_list					*listnew(char **content, t_file *file);
void					fileadd_back(t_file **file, t_file *new);
t_file					*filenew(char *content, t_token_type type);
void					ft_lstclear(t_list **lst);
void					envsadd_back(t_env **tokens, t_env *new);
t_env					*envsnew(char *key_str, char *value_str);

/* ............ normal_quotes.c ............ */
char					*handle_quote(char *before, char *str, t_save **save,
							int code);
void					add_token(t_token **tokens, char *token_str, char c);
char					*concat_list(t_token **save);
char					*single_quotes(char *str, int *i);
char					*double_quotes(char *str, int *i);

/* ............ quotes.c ............ */
char					*is_quote(char *left, t_token **tokens, char c,
							int code);
char					*single_quote(char *str, char c, t_token **save,
							int code);

/* ............ expand.c ............ */
char					*expand_token_1(char *str, int *i, int *end);
char					*ft_getenv(char *str);
char					*copy_begin(char *src, int end);
char					*expand_token(char *str, t_save **tokens, char *final);
char					*final_expand(char *str, int code);

/* ............ garbage.c ............ */
void					*gc_alloc(size_t size);
void					gc_free(t_collector **gc, void *ptr);
void					gc_clean(void);
void					unlink_files(void);

/* ............ error_helpers.c ............ */
int						char_count(char *str, char c);
char					*adjac_help(char a, char b);
char					*is_even(char *str);
char					*check_red(char *str);

/* ............ syntax_error.c ............ */
char					*error_token(t_token *tokens);
char					*adjacent_char_null(char *str);
int						is_pipe_(t_token *token);

/* ............ syntax_error2.c ............ */
int						check_odd_quotes(char *cmd);
int						count_heredoc(t_token *tokens);
int						syntax(char *cmd);

/* ............ syntax_error3.c ............ */
char					*is_same_adjacent(t_token *curr, t_token *next);
char					*semi_col(t_token *tokens);
void					print_error(char *str);
int						is_same(t_token *token, char *str);

/* ............ herdoc.c ............ */
char					*generate_name(void);
void					here_doc(t_list *tokens);
void					handle_ctrl_c(int sig);
void					child_proces(int fd, char *delm);
void					init_seg(t_list *list);

/* ............ for debug ............ */
void					print_double(int in, t_list *list);
void					print_list(t_list *list);
void					print_tokens(t_token *head, char *str);
void					printf_env(t_env *env);
void					print_files(t_collector *head);

/* ............ env.c ............ */
void					gc_fileaddback(t_collector **files, t_collector *new);
t_collector				*gc_filenew(char *content);
void					initiale_env(char **env);
void					env_struct(t_env **envr, char *key_str,
							char *value_str);
void					handle_signal(int sig);
void					ft_exec(t_list *list);

/* test */
char					*generate_path(char *name);
#endif
