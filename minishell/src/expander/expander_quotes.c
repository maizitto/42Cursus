/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expander_quotes.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mmasitto <mmasitto@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/21 11:15:31 by mmasitto          #+#    #+#             */
/*   Updated: 2024/09/22 17:54:41 by mmasitto         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	handle_around_quotes(char **str, int is_double_quote)
{
	if (is_double_quote == 1)
	{
		if (ft_strlen(*str) > 0 && (*str)[0] == '\"')
			substitute_str(str, 0, 1, "");
		if (ft_strlen(*str) > 2 && (*str)[ft_strlen(*str) - 1] == '\"'
			&& (*str)[ft_strlen(*str) - 2] != '\\')
			substitute_str(str, ft_strlen(*str) - 1, ft_strlen(*str), "");
	}
	if (is_double_quote == 0)
	{
		if (ft_strlen(*str) > 0 && (*str)[0] == '\'')
			substitute_str(str, 0, 1, "");
		if ((*str)[ft_strlen(*str) - 1] == '\'')
			substitute_str(str, ft_strlen(*str) - 1, ft_strlen(*str), "");
	}
}

void	handle_quotes(char **str)
{
	int	i;
	int	start;

	start = 0;
	if ((*str)[0] == '"')
		start = 1;
	i = start;
	while ((*str)[i])
	{
		if ((!start && (*str)[i] == '\'') || (*str)[i] == '\"')
		{
			substitute_str(str, i, i + 1, "");
			i = start;
			continue ;
		}
		else if ((*str)[i] == '\\' && ((*str)[i + 1] == '\'' || (*str)[i
				+ 1] == '"'))
		{
			substitute_str(str, i, i + 2, "");
			i = start;
			continue ;
		}
		i++;
	}
}
