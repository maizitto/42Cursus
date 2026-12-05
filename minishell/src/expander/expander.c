/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expander.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mmasitto <mmasitto@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/21 11:15:31 by mmasitto          #+#    #+#             */
/*   Updated: 2024/10/14 13:29:09 by mmasitto         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static void	handle_quotes_and_expand(t_minishell *ms, t_token *token)
{
	char	*new_value;

	if (token->value && token->value[0] == '\'')
	{
		new_value = ft_strdup(token->value + 1);
		new_value[ft_strlen(new_value) - 1] = '\0';
		free(token->value);
		token->value = new_value;
	}
	else if (token->value && token->value[0] == '\"')
	{
		new_value = ft_strdup(token->value + 1);
		new_value[ft_strlen(new_value) - 1] = '\0';
		substitute_envs(ms, &new_value);
		free(token->value);
		token->value = new_value;
	}
	else if (ft_strchr(token->value, '$'))
		substitute_envs(ms, &token->value);
	substitute_escape_chars(&token->value, 0, 0);
	handle_escape_chars(&token->value, 0);
}

t_lexer	*expander(t_minishell *ms, t_lexer *lex, t_list *node)
{
	t_token	*token;

	node = lex->tokens;
	while (node)
	{
		token = (t_token *)node->content;
		if (token->type == EXIT_STATUS)
			exit_process(ms, token);
		if (token->type == WORD || token->type == DOLLAR)
			handle_quotes_and_expand(ms, token);
		node = node->next;
	}
	return (lex);
}
