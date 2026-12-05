/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   structures.h                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mmasitto <mmasitto@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/23 12:22:43 by mmasitto          #+#    #+#             */
/*   Updated: 2024/10/01 21:12:44 by mmasitto         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef STRUCTURES_H
# define STRUCTURES_H

# include "include.h"
# include "stdbool.h"
# include "enum.h"
# include <sys/types.h>
# include "../../libft/libft.h"

typedef struct s_history
{
	t_list			*old_cmds;
	int				idx;
}					t_history;

typedef struct s_env
{
	char			*key;
	char			*value;
}					t_env;

typedef struct s_redirections
{
	t_red_type		from;
	t_red_type		to;
	char			*filename;
}					t_redir;

typedef struct s_command
{
	char			*command;
	char			**args;
	bool			heredoc;
	char			*heredoc_word;
	t_list			*redirections;
}					t_command;

typedef struct s_ebt
{
	t_command		*command;
	t_ebt_op		type;
	struct s_ebt	*left;
	struct s_ebt	*right;
}					t_ebt;

typedef struct s_minishell
{
	int				last_exit_status;
	int				saved_stdin;
	int				saved_stdout;
	int				saved_stderr;
	int				exit_ms;
	pid_t			pid;
	pid_t			*pids;
	t_ebt			*ebt;
	t_list			*env;
	t_history		history;
}					t_minishell;

typedef struct s_builtin
{
	const char		*name;
	void			(*builtin_func)(t_minishell *ms, char **args);
}					t_builtin;

typedef struct s_token
{
	int				input_start_index;
	int				current_index;
	char			*value;
	t_token_type	type;
}					t_token;

typedef struct s_lexer
{
	t_list			*tokens;
	int				size;
}					t_lexer;

typedef struct s_redir_mapping
{
	int			token_type;
	t_red_type	from;
	t_red_type	to;
	const char	*error_char;
}				t_redir_map;

#endif