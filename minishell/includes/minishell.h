/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mmasitto <mmasitto@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/14 12:09:03 by mmasitto          #+#    #+#             */
/*   Updated: 2024/10/11 15:37:40 by mmasitto         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include "include.h"
# include "structures.h"
# include "../../libft/libft.h"
# include "get_next_line.h"

//utils
void		error(char *msg, int err_code);
void		print_start(void);
void		clean_matrix(void **arr);
void		print_envs(t_list *env);
int			check_spaces_str(char *str);
char		*char_to_str(char c);
void		substitute_str(char **str, int start, int end, char *subst);
int			search_str(char *str, char **arr);
char		**expand_wildcard(char **args);
void		add_str(char ***array, char *str);
void		add_str_head(char ***array, char *str);
char		*file_to_str(int fd);
void		ms_append_history(t_minishell *ms, char *line);
int			search_in_matrix(char *str, char **arr);
int			handle_tab(int count, int key);
//cleaner
void		free_redir(void *ptr);
void		free_cmd(t_command *command);
void		clean_ebt(t_ebt *ebt);
void		clean_matrix(void **arr);
void		free_lexer(t_lexer *lexer);
void		destroy_env(void *content);
void		destroy_envs(t_minishell *ms);
void		destroy_minishell(t_minishell *ms);
void		destroy_history(t_minishell *ms);

//signals
void		init_sigs(void);
void		disable_echo(void);
void		handle_signals(int signum);
int			get_g_signal(void);
void		set_g_signal(int signum);

//init
void		init_minis(t_minishell *ms, char **envp);
void		add_env_node(t_list **env_list, char *key, char **env);
t_list		*extract_from_env(char **env);
int			ms_set_env(t_minishell *ms, char *key, char *value);
char		*ms_get_env(t_minishell *ms, char *key);
void		reset_ms(t_minishell *ms);
t_ebt		*init_ebt(void);
t_command	*create_command(void);
t_redir		*create_redir(void);

//input
char		*get_input(t_minishell *ms);
int			handle_input(t_minishell *ms, char *line);
char		*create_prompt(t_minishell *ms);
char		*get_prompt_user(t_minishell *ms);
char		*get_prompt_cd(t_minishell *ms);

//lexer
t_lexer		*lexer(char *input);
void		clean_token(void *ptr);
int			lexer_get_tokens(t_lexer *lex, char *input);
void		advance_lexer(t_lexer *lex, const char *input);
void		skip_whitespace(t_lexer *lex, const char *input);
void		push_token(t_lexer *lex, t_token *token);
void		push_and_advance(t_lexer *lex, t_token *token, const char *input);
t_token		*create_token(char *value, t_token_type type, int input_start_index,
				int current_index);
t_token		*init_token(void);
bool		check_char(char c, char type);
int			is_single_operator(char *input, int index);
int			is_double_operator(char *input, int index);
int			is_single_alone_operator(char c);
bool		ft_is_between_char(char *input, char *sub_input, char c);
int			is_between_quotes(char *input, char *c);
int			create_operator(t_lexer *lex, char *input);
int			create_single_alone_operator(t_lexer *lex, char *input);
int			create_parenthesis(t_lexer *lex, char *input);
int			create_double_operator(t_lexer *lex, char *input);
int			create_dollar(t_lexer *lex, char *input);
int			create_between_quotes(t_lexer *lex, char *input);
int			create_word(t_lexer *lex, char *input);

//expander
t_lexer		*expander(t_minishell *ms, t_lexer *lex, t_list *node);
void		exit_process(t_minishell *ms, t_token *token);
void		substitute_envs(t_minishell *ms, char **value);
void		handle_around_quotes(char **value, int is_double);
void		handle_quotes(char **value);
void		substitute_escape_chars(char **value, int i, int index);
void		handle_escape_chars(char **value, int newstr_len);
const char	**get_escape_chars_and_strings(void);

//parser
t_ebt		*parse(t_minishell *ms, t_lexer *lex);
t_ebt		*parse_expression(t_minishell *ms, t_list **tokens);
t_ebt		*b_expr_semicolon(t_minishell *ms, t_list **tokens);
t_ebt		*parse_b_expression(t_minishell *ms, t_list **tokens);
t_ebt		*parse_cmd(t_minishell *ms, t_list **tokens);
int			is_bracket(t_token *token, int type);
t_ebt		*handle_error(t_minishell *ms, char *msg);
int			handle_error_command(t_minishell *ms, t_command *command,
				const char *msg, const char *msg2);
int			handle_error_redir(t_minishell *ms, t_command *command,
				t_redir *redir, const char *msg);
t_ebt		*parse_word_or_angle(t_minishell *ms, t_list **tokens);
int			is_binary_token(t_token *tk, int is_semicolon);
t_token		*get_next_token(t_list *tokens);
t_token		*consume_token(t_list **tokens);
void		*expect_token(t_minishell *ms, t_list **tkns,
				t_token_type exp_type, char *err_msg);
int			handle_double_angle_bracket(t_minishell *ms, t_command *command,
				t_redir *redir, t_list **tokens);
int			parser_handle_redirections(t_minishell *ms, t_command *command,
				t_list **tokens);
int			handle_angle_bracket_first_token(t_minishell *ms,
				t_command *command, t_list **tokens, t_token *token);
t_ebt		*parse_parenthesis(t_minishell *ms,
				t_list **tokens, t_token *token);
t_ebt		*parse_bracket(t_minishell *ms,
				t_list **tokens, t_token *token);
t_ebt		*parse_curly(t_minishell *ms,
				t_list **tokens, t_token *token);
t_ebt		*parse_square(t_minishell *ms,
				t_list **tokens, t_token *token);

//builtin
int			is_builtin(char *command);
void		b_echo(t_minishell *ms, char **args);
void		b_clear(t_minishell *ms, char **args);
void		b_credits(t_minishell *ms, char **args);
void		b_pwd(t_minishell *ms, char **args);
void		b_cd(t_minishell *ms, char **args);
char		*resolve_new_path(t_minishell *ms, char **args);
void		b_env(t_minishell *ms, char **args);
void		b_unset(t_minishell *ms, char **args);
void		b_exit(t_minishell *ms, char **args);
void		b_exec(t_minishell *ms, t_command *command);
void		b_export(t_minishell *ms, char **args);
void		print_export_envs(t_minishell *ms);

//executor
void		executor(t_minishell *ms);
int			execute(t_minishell *ms, t_ebt *ebt);
int			fork_and_exec(t_minishell *ms, t_command *command);
void		save_redir(t_minishell *ms);
void		restore_redir(t_minishell *ms);
int			handle_redir(t_minishell *ms, t_command *command);
char		*heredoc(t_command *command);
int			heredoc_command(t_minishell *ms, t_command *command);
int			heredoc_redir(t_minishell *ms, t_list *r_node, char *h_input);
int			open_redir_file(t_minishell *ms, char *filename, int flags);
int			fork_and_exec(t_minishell *ms, t_command *command);
char		*get_path_for_exec(t_minishell *ms, char *command, int *exit_code);
int			check_file_permissions(const char *filepath, int flags);
int			exec_pipe(t_minishell *ms, t_ebt *left, t_ebt *right);

#endif