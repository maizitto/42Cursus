/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signals.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mmasitto <mmasitto@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/14 12:38:30 by mmasitto          #+#    #+#             */
/*   Updated: 2024/10/01 21:19:54 by mmasitto         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static int	g_signal;

void	set_g_signal(int signum)
{
	g_signal = signum;
}

int	get_g_signal(void)
{
	return (g_signal);
}

void	handle_signals(int signum)
{
	set_g_signal(signum);
	if (signum == SIGINT)
	{
		rl_replace_line("", 0);
		rl_on_new_line();
		ft_printf("\n");
	}
	else if (signum == SIGQUIT)
	{
		rl_on_new_line();
	}
}

void	disable_echo(void)
{
	struct termios	attributes;

	tcgetattr(STDIN_FILENO, &attributes);
	attributes.c_lflag &= ~ECHOCTL;
	tcsetattr(STDIN_FILENO, TCSAFLUSH, &attributes);
}

void	init_sigs(void)
{
	sigaction(SIGINT, &(struct sigaction){.sa_handler = &handle_signals}, NULL);
	sigaction(SIGQUIT, &(struct sigaction){.sa_handler = SIG_IGN}, NULL);
	disable_echo();
}
