/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mmasitto <mmasitto@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/21 11:15:31 by mmasitto          #+#    #+#             */
/*   Updated: 2024/10/05 10:22:11 by mmasitto         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static t_ebt	*new_ebt(t_token_type type, t_ebt *left, t_ebt *right)
{
	t_ebt		*node;

	node = (t_ebt *)malloc(sizeof(t_ebt));
	if (node == NULL)
		return (NULL);
	node->command = NULL;
	node->left = left;
	node->right = right;
	if (type == DAND)
		node->type = EBT_OP_AND;
	else if (type == OR)
		node->type = EBT_OP_OR;
	else if (type == PIPE)
		node->type = EBT_OP_PIPE;
	else if (type == SEMICOLON)
		node->type = EBT_OP_SEMICOLON;
	else
		node->type = EBT_OP_COMMAND;
	return (node);
}

t_ebt	*parse_b_expression(t_minishell *ms, t_list **tokens)
{
	t_ebt	*left;
	t_ebt	*right;
	t_token	*token;

	left = parse_cmd(ms, tokens);
	if (left == NULL)
		return (NULL);
	while (is_binary_token(get_next_token(*tokens), 0))
	{
		token = consume_token(tokens);
		right = parse_cmd(ms, tokens);
		if (right == NULL)
		{
			clean_ebt(left);
			return (NULL);
		}
		left = new_ebt(token->type, left, right);
	}
	return (left);
}

t_ebt	*b_expr_semicolon(t_minishell *ms, t_list **tokens)
{
	t_ebt	*left;
	t_ebt	*right;
	t_token	*tk;

	left = parse_b_expression(ms, tokens);
	if (left == NULL)
		return (NULL);
	while (is_binary_token(get_next_token(*tokens), 1))
	{
		tk = consume_token(tokens);
		right = parse_b_expression(ms, tokens);
		if (right == NULL)
		{
			if (ms->last_exit_status != 0)
				return (clean_ebt(left), NULL);
			return (left);
		}
		left = new_ebt(tk->type, left, right);
	}
	return (left);
}

t_ebt	*parse_expression(t_minishell *ms, t_list **tokens)
{
	return (b_expr_semicolon(ms, tokens));
}

t_ebt	*parse(t_minishell *ms, t_lexer *lexer)
{
	t_list	*tokens;
	t_ebt	*ebt;

	tokens = lexer->tokens;
	ebt = NULL;
	ebt = parse_expression(ms, &tokens);
	if (ebt == NULL)
		return (NULL);
	return (ebt);
}
