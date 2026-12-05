/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   b_exit.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mmasitto <mmasitto@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/06 09:40:12 by mmasitto          #+#    #+#             */
/*   Updated: 2024/10/01 13:19:29 by mmasitto         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/minishell.h"

static int	special_chars(t_minishell *ms, char *arg)
{
	if (ft_strchr(arg, '+'))
	{
		ms->exit_ms = 100;
		return (0);
	}
	if (ft_strchr(arg, '-'))
	{
		ms->exit_ms = 156;
		return (0);
	}
	return (1);
}

static int	numeric_args(t_minishell *ms, char *arg)
{
	int	i;

	i = 0;
	while (arg[i])
	{
		if (!ft_isdigit(arg[i]))
		{
			ft_putstr_fd(" numeric argument required\n", STDERR_FILENO);
			ms->exit_ms = 2;
			return (0);
		}
		i++;
	}
	return (1);
}

void	b_exit(t_minishell *ms, char **args)
{
	if (args && args[0] && args[1])
	{
		ft_putstr_fd(" too many arguments\n", STDERR_FILENO);
		ms->last_exit_status = 1;
		return ;
	}
	if (args && args[0])
	{
		if (special_chars(ms, args[0]) == 0)
			return ;
		if (numeric_args(ms, args[0]) == 0)
			return ;
		ms->exit_ms = ft_atoi(args[0]);
		return ;
	}
	ms->exit_ms = ms->last_exit_status;
}
