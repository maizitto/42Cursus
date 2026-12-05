/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_parenthesis.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mmasitto <mmasitto@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/21 11:15:31 by mmasitto          #+#    #+#             */
/*   Updated: 2024/09/30 21:22:28 by mmasitto         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

t_ebt	*parse_bracket(t_minishell *ms, t_list **tokens,
		t_token *token)
{
	t_ebt	*ebt;

	ebt = init_ebt();
	ebt->type = EBT_OP_SUBSHELL;
	ebt->left = parse_expression(ms, tokens);
	if (ebt->left == NULL || !tokens || !*tokens
		|| !get_next_token(*tokens)->value)
	{
		if (expect_token(ms, tokens, token->type + 1, "syntax error ')'\n")
			== NULL)
		{
			clean_ebt(ebt);
			return (NULL);
		}
	}
	if (expect_token(ms, tokens, token->type + 1, "expected )\n") == NULL)
	{
		clean_ebt(ebt);
		return (NULL);
	}
	return (ebt);
}

t_ebt	*parse_curly(t_minishell *ms, t_list **tokens,
		t_token *token)
{
	t_ebt	*ebt;

	ebt = init_ebt();
	ebt->type = EBT_OP_SUBSHELL;
	ebt->left = parse_expression(ms, tokens);
	if (ebt->left == NULL || !tokens || !*tokens
		|| !get_next_token(*tokens)->value)
	{
		expect_token(ms, tokens, token->type + 1,
			"syntax error unexpected '}'\n");
		clean_ebt(ebt);
		return (NULL);
	}
	if (expect_token(ms, tokens, token->type + 1, "expected }\n") == NULL)
	{
		clean_ebt(ebt);
		return (NULL);
	}
	return (ebt);
}

t_ebt	*parse_square(t_minishell *ms, t_list **tokens,
		t_token *token)
{
	t_ebt	*ebt;

	ebt = init_ebt();
	ebt->type = EBT_OP_SUBSHELL;
	ebt->left = parse_expression(ms, tokens);
	if (ebt->left == NULL || !tokens || !*tokens
		|| !get_next_token(*tokens)->value)
	{
		if (expect_token(ms, tokens, token->type + 1,
				"syntax error ']'\n") == NULL)
		{
			clean_ebt(ebt);
			return (NULL);
		}
	}
	if (expect_token(ms, tokens, token->type + 1, "expected ]\n") == NULL)
	{
		clean_ebt(ebt);
		return (NULL);
	}
	return (ebt);
}

t_ebt	*parse_parenthesis(t_minishell *ms, t_list **tokens, t_token *token)
{
	t_ebt	*ebt;

	consume_token(tokens);
	if (token->type == O_BRACKETS)
		ebt = parse_bracket(ms, tokens, token);
	else if (token->type == O_CURLY)
		ebt = parse_curly(ms, tokens, token);
	else if (token->type == O_SQUARE)
		ebt = parse_square(ms, tokens, token);
	else
	{
		ebt = parse_expression(ms, tokens);
		if (expect_token(ms, tokens, C_PARENTHESES, "expected ')'\n") == NULL)
		{
			clean_ebt(ebt);
			return (NULL);
		}
	}
	return (ebt);
}

int	is_bracket(t_token *token, int type)
{
	if (token == NULL)
		return (0);
	if (type == 0)
		return (token->type == O_SQUARE || token->type == O_CURLY
			|| token->type == O_BRACKETS
			|| token->type == O_ANGLE_BRACKET
			|| token->type == O_DANGLE_BRACKET);
	else if (type == 1)
		return (token->type == C_SQUARE || token->type == C_CURLY
			|| token->type == C_BRACKETS
			|| token->type == C_ANGLE_BRACKET
			|| token->type == C_DANGLE_BRACKET);
	else if (type == 2)
		return (token->type == O_ANGLE_BRACKET || token->type == C_ANGLE_BRACKET
			|| token->type == O_DANGLE_BRACKET
			|| token->type == C_DANGLE_BRACKET);
	return (0);
}
