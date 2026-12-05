/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mmasitto <mmasitto@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/14 12:44:55 by mmasitto          #+#    #+#             */
/*   Updated: 2024/10/01 13:19:29 by mmasitto         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	print_start(void)
{
	ft_printf("Welcome to Minishell\n");
	ft_printf("Type 'exit' to quit\n");
}

void	print_envs(t_list *env)
{
	t_env	*env_s;

	if (env == NULL)
	{
		ft_printf("Empty Env\n");
		return ;
	}
	while (env)
	{
		env_s = (t_env *)env->content;
		ft_printf("%s=%s\n", env_s->key, env_s->value);
		env = env->next;
	}
}

int	check_spaces_str(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (str[i] != ' ' && str[i] != '\t' && str[i] != '\n' && str[i] != '\r')
			return (0);
		i++;
	}
	return (1);
}

char	*char_to_str(char c)
{
	char	*str;

	str = (char *)malloc(2 * sizeof(char));
	if (str == NULL)
		return (NULL);
	str[0] = c;
	str[1] = '\0';
	return (str);
}

void	substitute_str(char **str, int start, int end, char *sub)
{
	char	*newstr;
	int		sub_len;
	int		i;
	int		newstr_len;
	int		j;

	sub_len = ft_strlen(sub);
	newstr_len = ft_strlen(*str) - (end - start) + sub_len;
	newstr = malloc(sizeof(char) * newstr_len + 1);
	if (!newstr)
		error("MALLOC ERROR", 0);
	i = -1;
	while (++i < start)
		newstr[i] = (*str)[i];
	j = 0;
	while (i < start + sub_len)
		newstr[i++] = sub[j++];
	while (i < newstr_len)
		newstr[i++] = (*str)[end++];
	newstr[i] = '\0';
	free(*str);
	*str = newstr;
}
