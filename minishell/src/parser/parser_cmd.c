/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_cmd.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mmasitto <mmasitto@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/21 11:15:31 by mmasitto          #+#    #+#             */
/*   Updated: 2024/09/30 21:34:34 by mmasitto         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static int	is_primary(t_token *token)
{
	if (token == NULL)
		return (0);
	return (token->type == WORD || token->type == INSTRUCTION
		|| token->type == DOLLAR || token->type == EXIT_STATUS
		|| token->type == CMD_SUB || token->type == SINGLE_Q
		|| token->type == DOUBLE_Q || token->type == BSLASH
		|| token->type == O_ANGLE_BRACKET || token->type == C_ANGLE_BRACKET
		|| token->type == O_DANGLE_BRACKET || token->type == C_DANGLE_BRACKET);
}

t_command	*handle_initial_token(t_minishell *ms, t_list **tokens,
		t_token *token)
{
	t_command	*command;

	command = create_command();
	if (token->type == WORD)
		command->command = ft_strdup(token->value);
	else if (!handle_angle_bracket_first_token(ms, command, tokens, token))
		return (NULL);
	return (command);
}

bool	process_inner_tokens(t_minishell *ms, t_command *command,
		t_list **tokens)
{
	while (is_primary(get_next_token(*tokens)))
	{
		if (is_bracket(get_next_token(*tokens), 2))
		{
			if (!parser_handle_redirections(ms, command, tokens))
				return (false);
		}
		else if (get_next_token(*tokens)->type == BSLASH)
		{
			consume_token(tokens);
			continue ;
		}
		else if (get_next_token(*tokens)->type == CMD_SUB)
		{
			handle_error_command(ms, command, "substitution not available", "");
			return (false);
		}
		else
			add_str(&command->args,
				ft_strdup((consume_token(tokens))->value));
	}
	return (true);
}

t_ebt	*parse_word_or_angle(t_minishell *ms, t_list **tokens)
{
	t_token		*token;
	t_command	*command;
	t_ebt		*ebt;

	token = consume_token(tokens);
	command = handle_initial_token(ms, tokens, token);
	if (command == NULL)
		return (NULL);
	if (!process_inner_tokens(ms, command, tokens))
		return (NULL);
	ebt = init_ebt();
	ebt->command = command;
	return (ebt);
}

t_ebt	*parse_cmd(t_minishell *ms, t_list **tokens)
{
	t_token	*token;
	t_ebt	*ebt;

	token = get_next_token(*tokens);
	ebt = NULL;
	if (token == NULL || is_bracket(token, 1))
		return (handle_error(ms, "Error: unexpected end of command"));
	if (token->type != WORD && !is_bracket(token, 0)
		&& !is_bracket(token, 2))
		return (handle_error(ms, "parse error: unexpected token"));
	else if (token->type == WORD || !is_bracket(token, 2))
		ebt = parse_word_or_angle(ms, tokens);
	else if (!is_bracket(token, 0))
		ebt = parse_parenthesis(ms, tokens, token);
	return (ebt);
}
