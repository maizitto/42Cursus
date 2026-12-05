/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mmasitto <mmasitto@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/21 11:38:31 by mmasitto          #+#    #+#             */
/*   Updated: 2024/10/05 09:39:07 by mmasitto         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

bool	check_char(char c, char type)
{
	if (type == 's')
		return (c == ' ' || c == '\t' || c == '\n'
			|| c == '\v' || c == '\f' || c == '\r');
	else if (type == 'p')
		return (c == '(' || c == ')' || c == '{'
			|| c == '}' || c == '[' || c == ']');
	else if (type == 'd')
		return (c == '$');
	else if (type == 'q')
		return (c == '\'' || c == '"');
	else if (type == 'o')
		return (c == '<' || c == '|' || c == '>');
	return (false);
}

int	lexer_get_tokens(t_lexer *lex, char *input)
{
	int			flag;

	flag = 1;
	while (input[lex->size] && flag)
	{
		skip_whitespace(lex, input);
		if (input[lex->size] == '\0')
			break ;
		if (check_char(input[lex->size], 'p'))
			flag = create_parenthesis(lex, input);
		else if (is_single_operator(input, lex->size))
			flag = create_operator(lex, input);
		else if (check_char(input[lex->size], 'd'))
			flag = create_dollar(lex, input);
		else if (check_char(input[lex->size], 'q'))
			flag = create_between_quotes(lex, input);
		else if (is_single_alone_operator(input[lex->size]))
			flag = create_single_alone_operator(lex, input);
		else if (is_double_operator(input, lex->size))
			flag = create_double_operator(lex, input);
		else
			flag = create_word(lex, input);
	}
	return (flag);
}

void	clean_token(void *ptr)
{
	t_token	*token;

	token = (t_token *)ptr;
	free(token->value);
	free(token);
}

void	free_lexer(t_lexer *lex)
{
	ft_lstclear(&lex->tokens, clean_token);
	free(lex);
}

t_lexer	*lexer(char *input)
{
	t_lexer	*lexer;

	lexer = malloc(sizeof(t_lexer));
	if (!lexer)
		return (NULL);
	lexer->size = 0;
	lexer->tokens = NULL;
	if (lexer_get_tokens(lexer, input))
		return (lexer);
	ft_printf("Lexer error\n");
	return (NULL);
}
