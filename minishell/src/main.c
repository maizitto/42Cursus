/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mmasitto <mmasitto@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/22 12:03:31 by mmasitto          #+#    #+#             */
/*   Updated: 2024/10/11 15:52:46 by mmasitto         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

static int	start(t_minishell *ms)
{
	char	*line;
	int		status;

	while (1)
	{
		reset_ms(ms);
		line = get_input(ms);
		if (!line)
			return (ms->last_exit_status);
		if (!handle_input(ms, line))
			continue ;
		executor(ms);
		if (get_g_signal() != 0)
		{
			ms->last_exit_status = get_g_signal() + 128;
			set_g_signal(0);
		}
		if (ms->exit_ms != -1)
		{
			status = ms->exit_ms;
			break ;
		}
	}
	return (status);
}

int	main(int ac, char **av, char **envp)
{
	t_minishell	ms;
	int			ret;

	ret = 0;
	if (ac != 1 || av[1])
		error(ERR_ARGS, 0);
	init_sigs();
	init_minis(&ms, envp);
	print_start();
	ret = start(&ms);
	destroy_minishell(&ms);
	return (ret);
}
