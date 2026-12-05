/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_checks.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mmasitto <mmasitto@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/21 11:15:31 by mmasitto          #+#    #+#             */
/*   Updated: 2024/10/05 09:50:20 by mmasitto         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int	is_single_alone_operator(char c)
{
	return (c == ';' || c == '\n' || c == '\\');
}

int	is_single_operator(char *input, int idx)
{
	if (!input)
		return (0);
	return (check_char(input[idx], 'o') == 1
		&& check_char(input[idx + 1], 'o') != 1);
}

int	is_double_operator(char *input, int idx)
{
	char	c;

	if (!input)
		return (0);
	c = input[idx];
	return ((c == '|' || c == '&' || c == '<' || c == '>')
		&& c == input[idx + 1]);
}

int	is_between_quotes(char *input, char *c)
{
	if (ft_is_between_char(input, c, '\''))
		return (1);
	if (ft_is_between_char(input, c, '"'))
		return (1);
	return (0);
}
