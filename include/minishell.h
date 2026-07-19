/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qijin <qijin@learner.42.tech>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/07 13:06:52 by qijin             #+#    #+#             */
/*   Updated: 2026/06/07 13:07:06 by qijin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include <unistd.h>
# include <stdio.h>
# include <stdlib.h>
# include "../libft/libft.h"
# include <readline/readline.h>
# include <signal.h>
# include <readline/history.h>
# include <fcntl.h>
# include <sys/wait.h>
# include <sys/stat.h>

extern volatile sig_atomic_t	g_signal;

typedef enum e_token_type
{
	T_WORD,
	T_PIPE,
	T_REDIR_IN,
	T_REDIR_OUT,
	T_APPEND,
	T_HEREDOC
}	t_token_type;

typedef struct s_token
{
	char			*value;
	t_token_type	type;
	struct s_token	*next;
}	t_token;

typedef struct s_redir
{
	int				type;
	char			*file;
	int				heredoc_fd;
	int				heredoc_expand;
	struct s_redir	*next;
}	t_redir;

typedef struct s_cmd
{
	char			**argv;
	t_redir			*redirs;
	struct s_cmd	*next;
}	t_cmd;

typedef struct s_env
{
	char			*key;
	char			*value;
	struct s_env	*next;
}	t_env;

typedef struct s_data
{
	t_cmd	*cmd_list;
	t_env	*env_list;
	int		exit_status;
}	t_data;

/* expander */
char	*expand_variable(char *str, t_data *data);
char	*expand_one_word(char *str, t_data *data);
void	expand_cmd(t_data *data);
int		val_len(char *str);
char	*remplace_val(char *str, char *value, int pos, int name_len);
char	*remove_quotes(char *str);
char	*expand_exit_status(char *res, int *i, t_data *data);
char	*find_dollar(char *res, int *i, t_data *data);
void	expand_argv(t_cmd	*cmd, t_data *data);
void	expand_redirs(t_cmd *cmd, t_data *data);
void	remove_empty_args(t_cmd *cmd);
int		remove_quotes_part(char c, int *dbl, int *single);
int		expand_variable_part(char c, int *single, int *dbl);
int		is_empty_quotes(char *str);

/* heredoc */
int		is_same(char *dest, char *src);
int		handle_heredoc(t_redir *redir, t_data *data);
void	read_heredoc(int fd, t_redir *redir, t_data *data);
char	*handle_heredoc_part(char *line, t_redir *redir, t_data *data);

/* lexer */
int		handle_operator(char *line, int *i, t_token **tokens);
int		handle_pipe(char *line, int *i, t_token **tokens);
int		handle_word(char *line, int *i, t_token **tokens);
int		extract_quote(char *line, int *i);
char	*extract_word(char *line, int *i);
int		ft_isspace(char c);
t_token	*lexer(char *line);
t_token	*new_token(char *value, t_token_type type);
void	add_token(t_token **list, t_token *new);

/* parser */
t_cmd	*new_cmd(void);
void	add_cmd(t_cmd **list, t_cmd *new);
int		count_args(char **argv);
int		count_args(char **argv);
int		add_args(t_cmd *cmd, char *word);
t_cmd	*parser(t_token *tokens);

t_redir	*new_redir(int type, char *file);
void	add_redir(t_cmd *cmd, t_redir *new);
void	free_redirs(t_redir *redirs);
int		handle_redir(t_cmd *current, t_token **tokens);
int		handle_heredocs(t_cmd *current, t_token **tokens);
int		parser_part(t_cmd **current, t_token **tokens, t_cmd *head);

/* utils */
int		check_syntax(t_token *tokens);
int		is_special(t_token_type s);
int		check_pipe(t_token *current);
int		check_redir(t_token *current);

/* executor */
void	free_tokens(t_token *tokens);
void	free_cmds(t_cmd *list);
void	free_split(char **split);
char	*get_cmd_path(char *cmd, t_env *env_list, t_data *data);
int		apply_redirection(t_cmd *cmd);
void	check_dir_error(char *cmd_name);
void	execute_child_process(t_data *data, t_cmd *cmd);
int		execute_pipeline(t_data *data);
int		executor(t_data *data);

/* builtins */
char	*get_export_value(char *arg);
int		is_valide(char *arg);
int		has_equal(char *arg);
int		print_export(t_env *env);

int		builtin_export_part(char *argv, t_data *data);
int		builtin_export(t_data *data, t_cmd *cmd);
int		builtin_env(t_data *data);
int		count_argv(t_cmd *cmd);
char	*find_cd_path(t_data *data, t_cmd *cmd);
int		builtin_cd(t_data *data, t_cmd *cmd);
char	*get_export_key(char *arg);
char	*get_export_value(char *arg);
int		is_valide(char *arg);
int		has_equal(char *arg);
int		print_export(t_env *env);

int		builtin_export_part(char *argv, t_data *data);
int		builtin_export(t_data *data, t_cmd *cmd);
int		builtin_env(t_data *data);
int		count_argv(t_cmd *cmd);
char	*find_cd_path(t_data *data, t_cmd *cmd);
int		builtin_cd(t_data *data, t_cmd *cmd);
int		builtin_echo(t_cmd *cmd);
int		builtin_pwd(void);
int		builtin_unset(t_data *data, t_cmd *cmd);
int		builtin_exit(t_data *data, t_cmd *cmd);
int		run_builtin(t_data *data, t_cmd *cmd);
int		is_builtin(t_cmd *cmd);
void	free_data(t_data *data);
int		is_numeric(char *str);
int		builtin_exit(t_data *data, t_cmd *cmd);
void	update_pwd(t_data *data, char *oldpwd);
int		is_n_option(char *str);
char	*get_oldpwd(t_data *data);

/* signals */
void	handle_sigint(int sig);
void	setup_interactive_signals(void);
void	setup_child_signals(void);
void	setup_ignore_signals(void);

/* env */
int		ft_strcmp(const char *s1, const char *s2);
t_env	*env_new(char *key, char *value);
void	env_add_back(t_env **env, t_env *new);
t_env	*init_env(char **envp);
char	*env_get(t_env *env, char *key);
void	free_env(t_env *env);
int		env_set(t_env **env, char *key, char *value);
void	free_env_node(t_env *node);
int		unset_first(t_env **env, char *key);
int		env_unset(t_env **env, char *key);
int		env_size(t_env *env);
char	*env_join(char *key, char *value);
void	free_array_n(char **res, int i);
char	**env_to_array(t_env *env);
int		env_add_key_only(t_env **env, char *key);
void	update_shlvl(t_env **env);

/* main*/
void	handle_sigint(int sig);
void	setup_interactive_signals(void);
void	setup_child_signals(void);
void	setup_ignore_signals(void);

#endif
