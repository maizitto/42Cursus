/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_redir.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mmasitto <mmasitto@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/21 11:15:31 by mmasitto          #+#    #+#             */
/*   Updated: 2024/09/30 17:36:33 by mmasitto         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static int	set_redir_value(t_redir *redir, t_list **tokens, int from, int to)
{
	t_token	*token;

	token = consume_token(tokens);
	if (token == NULL || token->value == NULL)
		return (0);
	redir->from = from;
	redir->to = to;
	redir->filename = ft_strdup(token->value);
	return (1);
}

static t_redir_map	*get_redir_map(int token_type)
{
	int							i;
	static const t_redir_map	redir_map[] = {
	{O_ANGLE_BRACKET, RT_STDIN, RT_READ, "<"},
	{C_ANGLE_BRACKET, RT_STDOUT, RT_WRITE, ">"},
	{C_DANGLE_BRACKET, RT_STDOUT, RT_APPEND, ">>"},
	{0, 0, 0, NULL}
	};

	i = 0;
	while (redir_map[i].token_type != 0)
	{
		if (redir_map[i].token_type == token_type)
			return ((t_redir_map *)&redir_map[i]);
		i++;
	}
	return (NULL);
}

int	handle_double_angle_bracket(t_minishell *ms, t_command *command,
		t_redir *redir, t_list **tokens)
{
	t_token	*token;

	command->heredoc = true;
	token = consume_token(tokens);
	if (token == NULL || token->value == NULL)
		return (handle_error_redir(ms, command, redir, "<<"));
	redir->to = 0;
	command->redirections = ft_lstnew(redir);
	command->heredoc_word = ft_strdup(token->value);
	return (1);
}

int	parser_handle_redirections(t_minishell *ms, t_command *command,
		t_list **tokens)
{
	t_token		*token;
	t_redir		*redir;
	t_redir_map	*redir_map;

	if (!is_bracket(get_next_token(*tokens), 2))
		return (1);
	token = consume_token(tokens);
	redir = create_redir();
	if (token->type == O_DANGLE_BRACKET)
		return (handle_double_angle_bracket(ms, command, redir, tokens));
	else
	{
		redir_map = get_redir_map(token->type);
		if (redir_map == NULL || !set_redir_value(redir, tokens,
				redir_map->from, redir_map->to))
			return (handle_error_redir(ms, command, redir,
					redir_map->error_char));
	}
	if (command->redirections == NULL)
		command->redirections = ft_lstnew(redir);
	else
		ft_lstadd_back(&command->redirections, ft_lstnew(redir));
	return (1);
}

int	handle_angle_bracket_first_token(t_minishell *ms, t_command *command,
		t_list **tokens, t_token *token)
{
	t_redir	*redir;

	if (token->type == O_ANGLE_BRACKET || token->type == C_DANGLE_BRACKET)
		return (handle_error_command(ms, command, "Error: unexpected token",
				token->value));
	else if (token->type == O_DANGLE_BRACKET)
	{
		token = consume_token(tokens);
		command->heredoc = true;
		if (token != NULL && token->type == WORD)
			command->heredoc_word = ft_strdup(token->value);
		else
			return (handle_error_command(ms, command,
					"Error: expected command after", "'<<'"));
	}
	else if (token->type == C_ANGLE_BRACKET)
	{
		redir = create_redir();
		if (!set_redir_value(redir, tokens, RT_STDOUT, RT_WRITE))
			return (handle_error_redir(ms, command, redir, ">"));
		command->redirections = ft_lstnew(redir);
	}
	return (1);
}
