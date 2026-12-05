/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   glob.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mmasitto <mmasitto@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/14 12:38:30 by mmasitto          #+#    #+#             */
/*   Updated: 2024/10/01 11:10:26 by mmasitto         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static char	**copy_and_clean_args(char **args, char **exp_args, int count)
{
	char	**final_args;

	final_args = malloc(sizeof(char *) * (count + 2));
	if (!final_args)
	{
		perror("malloc");
		clean_matrix((void **)exp_args);
		return (NULL);
	}
	memcpy(final_args, exp_args, sizeof(char *) * count);
	final_args[count] = NULL;
	free(exp_args);
	clean_matrix((void **)args);
	return (final_args);
}

static void	add_to_args(char *name, char ***args, int *count)
{
	char	**new_args;

	new_args = malloc(sizeof(char *) * (*count + 1));
	if (!new_args)
	{
		perror("malloc");
		return ;
	}
	if (*args)
	{
		ft_memcpy(new_args, *args, sizeof(char *) * (*count));
		free(*args);
	}
	new_args[*count] = ft_strdup(name);
	*args = new_args;
	(*count)++;
}

static bool	check_pattern(const char *pattern, const char *filename)
{
	if (*pattern == '\0')
		return (*filename == '\0');
	if (*pattern == '*')
		return (check_pattern(pattern + 1, filename) || (*filename
				&& check_pattern(pattern, filename + 1)));
	if (*pattern == *filename)
		return (check_pattern(pattern + 1, filename + 1));
	return (false);
}

static void	expand_single_arg(char *arg, char ***args, int *count)
{
	DIR				*dir;
	struct dirent	*entry;
	bool			founded;

	founded = false;
	dir = opendir(".");
	if (!dir)
	{
		perror("opendir");
		return ;
	}
	entry = readdir(dir);
	while (entry != NULL)
	{
		if (check_pattern(arg, entry->d_name))
		{
			add_to_args(entry->d_name, args, count);
			founded = true;
		}
		entry = readdir(dir);
	}
	if (!founded)
		add_to_args(arg, args, count);
	closedir(dir);
}

char	**expand_wildcard(char **args)
{
	char	**exp_args;
	int		count;
	int		i;

	exp_args = NULL;
	count = 0;
	i = 0;
	while (args && args[i])
	{
		if (ft_strchr(args[i], '*') != NULL)
			expand_single_arg(args[i], &exp_args, &count);
		else
			add_to_args(args[i], &exp_args, &count);
		i++;
	}
	exp_args = copy_and_clean_args(args, exp_args, count);
	return (exp_args);
}
