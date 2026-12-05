/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mmasitto <mmasitto@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/21 11:42:46 by mmasitto          #+#    #+#             */
/*   Updated: 2024/10/05 09:43:21 by mmasitto         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	advance_lexer(t_lexer *lex, const char *input)
{
	if (input[lex->size] != '\0' && lex->size < (int)ft_strlen(input))
		lex->size++;
}

void	skip_whitespace(t_lexer *lex, const char *input)
{
	while (input[lex->size] && check_char(input[lex->size], 's') == 1)
		advance_lexer(lex, input);
}

void	push_token(t_lexer *lex, t_token *token)
{
	if (!lex->tokens)
		lex->tokens = ft_lstnew(token);
	else
		ft_lstadd_back(&lex->tokens, ft_lstnew(token));
}

void	push_and_advance(t_lexer *lex, t_token *token, const char *input)
{
	int	diff;

	push_token(lex, token);
	diff = token->current_index - token->input_start_index;
	while (diff > 0)
	{
		advance_lexer(lex, input);
		diff--;
	}
}

bool	ft_is_between_char(char *input, char *sub_input, char c)
{
	int	i;

	i = 0;
	while (input[i] && input[i] != c)
		i++;
	if (input[i] != c)
		return (0);
	while (input[i] && &input[i] != sub_input)
		i++;
	if (&input[i] != sub_input)
		return (0);
	while (input[i] && input[i] != c)
		i++;
	if (input[i] != c)
		return (0);
	return (1);
}
