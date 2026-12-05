/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_create_aux.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mmasitto <mmasitto@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/21 12:22:39 by mmasitto          #+#    #+#             */
/*   Updated: 2024/10/01 14:52:51 by mmasitto         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int	create_operator(t_lexer *lex, char *input)
{
	t_token_type	type;
	t_token			*token;
	char			*value;

	if (input[lex->size] == '&')
		type = AND;
	else if (input[lex->size] == '|')
		type = PIPE;
	else if (input[lex->size] == '<')
		type = O_ANGLE_BRACKET;
	else if (input[lex->size] == '>')
		type = C_ANGLE_BRACKET;
	else if (input[lex->size] == '!')
		type = MARK;
	else if (input[lex->size] == '+')
		type = OPERATORS;
	else if (input[lex->size] == '-')
		type = OPERATORS;
	else
		return (0);
	value = char_to_str(input[lex->size]);
	token = create_token(value, type, lex->size, lex->size + 1);
	push_and_advance(lex, token, input);
	return (1);
}

int	create_single_alone_operator(t_lexer *lex, char *input)
{
	t_token_type	type;
	t_token			*token;
	char			*value;

	type = 0;
	if (input[lex->size] == ';')
		type = SEMICOLON;
	else if (input[lex->size] == '\n')
		type = N_LINE;
	else if (input[lex->size] == '\\')
		type = BSLASH;
	else
		return (0);
	value = char_to_str(input[lex->size]);
	token = create_token(value, type, lex->size, lex->size + 1);
	push_and_advance(lex, token, input);
	return (1);
}

int	create_double_operator(t_lexer *lex, char *input)
{
	t_token_type	type;
	t_token			*token;
	char			*value;

	type = 0;
	if (ft_strncmp(&input[lex->size], "&&", 2) == 0)
		type = DAND;
	else if (ft_strncmp(&input[lex->size], "||", 2) == 0)
		type = OR;
	else if (ft_strncmp(&input[lex->size], "<<", 2) == 0)
		type = O_DANGLE_BRACKET;
	else if (ft_strncmp(&input[lex->size], ">>", 2) == 0)
		type = C_DANGLE_BRACKET;
	else
		return (0);
	value = ft_substr(input, lex->size, 2);
	token = create_token(value, type, lex->size, lex->size + 2);
	push_and_advance(lex, token, input);
	return (1);
}

static int	handle_quotes_lex(const char *input, int start, int is_double)
{
	int	i;

	i = 1;
	if (is_double == 0)
	{
		while (input[start + i] && input[start + i] != '\'')
			i++;
		return (i);
	}
	else
	{
		while (1)
		{
			while (input[start + i] && input[start + i] != '"'
				&& input[start + i - 1] != '\\')
				i++;
			if (input[start + i] && input[start + i + 1] == '"')
			{
				i += 2;
				continue ;
			}
			break ;
		}
		return (i);
	}
}

int	create_between_quotes(t_lexer *lex, char *input)
{
	t_token_type	type;
	char			*value;
	t_token			*token;
	int				i;

	i = 0;
	if (input[lex->size + i] == '\'')
		i = handle_quotes_lex(input, lex->size, 0);
	else if (input[lex->size + i] == '"')
		i = handle_quotes_lex(input, lex->size, 1);
	type = WORD;
	value = ft_substr(input, lex->size, i + 1);
	token = create_token(value, type, lex->size, lex->size + i + 1);
	push_and_advance(lex, token, input);
	return (1);
}
