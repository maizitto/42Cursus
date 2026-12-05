/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   b_vars.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mmasitto <mmasitto@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/06 09:40:12 by mmasitto          #+#    #+#             */
/*   Updated: 2024/10/01 15:55:06 by mmasitto         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/minishell.h"

void	b_echo(t_minishell *ms, char **args)
{
	bool	newline;
	int		i;

	(void)ms;
	newline = true;
	i = 0;
	if (search_in_matrix("-n", args) == 0)
	{
		i = 1;
		newline = false;
	}
	while (args && args[i])
	{
		ft_putstr_fd(args[i], STDOUT_FILENO);
		if (args[i + 1])
			ft_putchar_fd(' ', STDOUT_FILENO);
		i++;
	}
	if (newline)
		ft_putchar_fd('\n', STDOUT_FILENO);
}

void	b_clear(t_minishell *ms, char **args)
{
	(void)args;
	(void)ms;
	write(STDOUT_FILENO, "\033[H\033[J", 6);
}

void	b_credits(t_minishell *ms, char **args)
{
	(void)ms;
	(void)args;
	ft_printf("\n\nDeveloped by mmasitto & ldi-fior. "
		"Pleeeeease - fatecelo passare!\n\n\n");
}

void	b_pwd(t_minishell *ms, char **args)
{
	char	*pwd;

	(void)args;
	pwd = ms_get_env(ms, "PWD");
	ft_putstr_fd(pwd, STDOUT_FILENO);
	ft_putstr_fd("\n", STDOUT_FILENO);
	free(pwd);
}
