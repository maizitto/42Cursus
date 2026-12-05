/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mmasitto <mmasitto@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/21 11:15:31 by mmasitto          #+#    #+#             */
/*   Updated: 2024/10/02 22:13:10 by mmasitto         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int	is_binary_token(t_token *tk, int is_semicolon)
{
	if (is_semicolon == 0)
	{
		if (tk == NULL)
			return (0);
		return (tk->type == DAND || tk->type == OR || tk->type == PIPE);
	}
	else
	{
		if (tk == NULL)
			return (0);
		return (tk->type == SEMICOLON);
	}
}

t_token	*get_next_token(t_list *tokens)
{
	t_token	*token;

	if (tokens == NULL)
		return (NULL);
	token = (t_token *)tokens->content;
	return (token);
}

t_token	*consume_token(t_list **tokens)
{
	t_token	*token;

	if (*tokens == NULL)
		return (NULL);
	token = (t_token *)(*tokens)->content;
	if (token == NULL)
		return (NULL);
	*tokens = (*tokens)->next;
	return (token);
}

void	*expect_token(t_minishell *ms, t_list **tkns,
	t_token_type exp_type, char *err_msg)
{
	t_token	*token;

	token = consume_token(tkns);
	if (!token)
	{
		if (ms->last_exit_status == 0)
			ft_printf("Error: %s\n", err_msg);
		ms->last_exit_status = 1;
		return (NULL);
	}
	else if (token->type != exp_type)
	{
		if (ms->last_exit_status == 0)
		{
			ft_printf("Error: %s\n", err_msg);
			ft_printf("got: %s\n", token->value);
		}
		ms->last_exit_status = 1;
		return (NULL);
	}
	return (token);
}
