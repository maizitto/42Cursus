/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expander_escapes.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mmasitto <mmasitto@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/21 11:15:31 by mmasitto          #+#    #+#             */
/*   Updated: 2024/09/22 18:08:50 by mmasitto         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

const char	**get_escape_chars_and_strings(void)
{
	static const char	escape_chars[] = {'\\', '\?', '\a', '\b', '\f', '\n',
		'\r', '\t', '\v'};
	static const char	*escape_strings[] = {"\\", "?", "a", "b", "f", "n", "r",
		"t", "v"};
	static const char	*escape_chars_and_strings[2];

	escape_chars_and_strings[0] = (const char *)escape_chars;
	escape_chars_and_strings[1] = (const char *)escape_strings;
	return ((const char **)escape_chars_and_strings);
}

void	substitute_escape_chars(char **str, int i, int index)
{
	char		*sub;
	const char	**escape_chars_and_strings;
	const char	*escape_chars;
	const char	**escape_strs;

	escape_chars_and_strings = get_escape_chars_and_strings();
	escape_chars = escape_chars_and_strings[0];
	escape_strs = (const char **)escape_chars_and_strings[1];
	i = 0;
	while ((*str)[i])
	{
		if ((*str)[i] == '\\')
		{
			index = search_str((*str + i + 1), (char **)escape_strs);
			if (index != -1)
			{
				sub = char_to_str(escape_chars[index]);
				substitute_str(str, i, i + 2, sub);
				free(sub);
			}
		}
		i++;
	}
}

static int	new_len(const char *str, const char *escape_chars)
{
	int	i;
	int	newstr_len;

	i = 0;
	newstr_len = ft_strlen(str);
	while (str[i])
	{
		if (str[i] == '\\')
		{
			if (ft_strchr(escape_chars, str[i + 1]))
			{
				newstr_len--;
				i++;
			}
		}
		i++;
	}
	return (newstr_len);
}

void	handle_escape_chars(char **str, int newstr_len)
{
	const char	*escape_chars;
	int			i;
	int			j;
	char		*newstr;

	escape_chars = get_escape_chars_and_strings()[0];
	newstr_len = new_len(*str, escape_chars);
	newstr = malloc(sizeof(char) * newstr_len + 1);
	if (newstr == NULL)
		return ;
	i = 0;
	j = 0;
	while ((*str)[i])
	{
		if ((*str)[i] == '\\')
			if (ft_strchr(escape_chars, (*str)[i + 1]))
				i++;
		newstr[j++] = (*str)[i++];
	}
	newstr[j] = '\0';
	free(*str);
	*str = newstr;
}
