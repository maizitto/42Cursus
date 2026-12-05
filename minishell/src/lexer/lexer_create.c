/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_create.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mmasitto <mmasitto@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/21 11:42:46 by mmasitto          #+#    #+#             */
/*   Updated: 2024/10/05 09:52:25 by mmasitto         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int	create_dollar(t_lexer *lex, char *input)
{
	t_token_type	type;
	char			*value;
	t_token			*token;

	if (ft_strncmp(&input[lex->size], "$?", 2) == 0
		&& check_char(input[lex->size + 2], 's') == 1)
	{
		type = EXIT_STATUS;
		value = ft_substr(input, lex->size, 2);
		token = create_token(value, type, lex->size, lex->size + 2);
		push_and_advance(lex, token, input);
		return (1);
	}
	else if (ft_strncmp(&input[lex->size], "$(", 2) == 0)
	{
		type = CMD_SUB;
		value = ft_substr(input, lex->size, 2);
		token = create_token(value, type, lex->size, lex->size + 2);
		push_and_advance(lex, token, input);
		return (1);
	}
	return (create_word(lex, input));
}

int	create_word(t_lexer *lex, char *input)
{
	int				len;
	t_token_type	type;
	char			*value;
	t_token			*token;

	len = 1;
	while (input[lex->size + len] && ft_isprint(input[lex->size + len])
		&& (check_char(input[lex->size + len], 's') == 0
			|| is_between_quotes(input, &input[lex->size + len]))
		&& check_char(input[lex->size + len], 'o') == 0
		&& !is_single_alone_operator(input[lex->size + len])
		&& check_char(input[lex->size + len], 'p') == 0)
		len++;
	type = WORD;
	value = ft_substr(input, lex->size, len);
	token = create_token(value, type, lex->size, lex->size + len);
	push_and_advance(lex, token, input);
	return (1);
}

t_token	*init_token(void)
{
	t_token	*token;

	token = malloc(sizeof(t_token));
	if (!token)
		return (NULL);
	token->input_start_index = 0;
	token->current_index = 0;
	token->value = NULL;
	token->type = 0;
	return (token);
}

int	create_parenthesis(t_lexer *lex, char *input)
{
	t_token_type	type;
	t_token			*token;
	char			*value;

	type = 0;
	if (input[lex->size] == '(')
		type = O_BRACKETS;
	else if (input[lex->size] == ')')
		type = C_BRACKETS;
	else if (input[lex->size] == '{')
		type = O_CURLY;
	else if (input[lex->size] == '}')
		type = C_CURLY;
	else if (input[lex->size] == '[')
		type = O_BRACKETS;
	else if (input[lex->size] == ']')
		type = C_BRACKETS;
	else
		return (0);
	value = char_to_str(input[lex->size]);
	token = create_token(value, type, lex->size, lex->size + 1);
	push_and_advance(lex, token, input);
	return (1);
}

t_token	*create_token(char *value, t_token_type type, int input_start_index,
		int current_index)
{
	t_token	*token;

	token = malloc(sizeof(t_token));
	if (!token)
		return (NULL);
	token->input_start_index = input_start_index;
	token->current_index = current_index;
	token->value = value;
	token->type = type;
	return (token);
}
