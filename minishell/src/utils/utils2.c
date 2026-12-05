/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils2.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mmasitto <mmasitto@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/14 12:44:55 by mmasitto          #+#    #+#             */
/*   Updated: 2024/10/01 13:12:30 by mmasitto         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int	search_str(char *str, char **arr)
{
	int	i;

	i = 0;
	if (!arr)
		return (-1);
	while (arr && arr[i])
	{
		if (ft_strncmp(str, arr[i], ft_strlen(arr[i])) == 0)
			return (i);
		i++;
	}
	return (-1);
}

void	add_str(char ***array, char *str)
{
	int		i;
	char	**new_array;

	i = 0;
	if (*array)
		while ((*array)[i])
			i++;
	new_array = malloc(sizeof(char *) * (i + 2));
	if (!new_array)
		return ;
	i = 0;
	if (*array)
	{
		while ((*array)[i])
		{
			new_array[i] = (*array)[i];
			i++;
		}
		free(*array);
	}
	new_array[i] = str;
	new_array[i + 1] = NULL;
	*array = new_array;
}

void	add_str_head(char ***array, char *str)
{
	int		i;
	char	**new_array;

	i = 0;
	if (*array)
		while ((*array)[i])
			i++;
	new_array = malloc(sizeof(char *) * (i + 2));
	i = 0;
	new_array[0] = str;
	if (*array)
	{
		while ((*array)[i])
		{
			new_array[i + 1] = (*array)[i];
			i++;
		}
		free(*array);
	}
	new_array[i + 1] = NULL;
	*array = new_array;
}

int	handle_tab(int count, int key)
{
	int	i;

	i = -1;
	while (++i < rl_point)
	{
		if (rl_line_buffer[i] != '\t')
			return (rl_complete(count, key));
	}
	rl_insert_text("\t");
	return (0);
}
