/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   input.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mmasitto <mmasitto@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/21 11:15:31 by mmasitto          #+#    #+#             */
/*   Updated: 2024/10/01 16:08:01 by mmasitto         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

char	*get_prompt_cd(t_minishell *ms)
{
	char	*tmp;
	char	*pwd;
	char	*home;
	char	*final;

	pwd = ms_get_env(ms, "PWD");
	if (!pwd)
		return (ft_strdup("___"));
	home = ms_get_env(ms, "HOME");
	if (!home)
		return (ft_strdup("___"));
	if (ft_strncmp(pwd, home, ft_strlen(home)) == 0)
		substitute_str(&pwd, 0, ft_strlen(home), "~");
	free(home);
	tmp = ft_strjoin("", pwd);
	final = ft_strjoin(tmp, "");
	free(pwd);
	free(tmp);
	return (final);
}

char	*get_prompt_user(t_minishell *ms)
{
	char	*tmp;
	char	*user;

	user = ms_get_env(ms, "USER");
	if (!user)
		return (ft_strdup("___"));
	if (ft_strncmp(user, "root", 4) == 0)
		tmp = ft_strdup("root");
	else
		tmp = ft_strdup(user);
	free(user);
	return (tmp);
}

char	*create_prompt(t_minishell *ms)
{
	char	*tmp[6];
	char	*prompt;

	tmp[0] = get_prompt_user(ms);
	tmp[1] = get_prompt_cd(ms);
	tmp[2] = ft_strjoin(LIGHT_RED, tmp[0]);
	tmp[3] = ft_strjoin(tmp[2], "@ms " LIGHT_BLUE);
	tmp[4] = ft_strjoin(tmp[1], LIGHT_GREEN);
	tmp[5] = ft_strjoin(tmp[3], tmp[4]);
	prompt = ft_strjoin(tmp[5], " $> " RESET_COLOR);
	free(tmp[0]);
	free(tmp[1]);
	free(tmp[2]);
	free(tmp[3]);
	free(tmp[4]);
	free(tmp[5]);
	return (prompt);
}

char	*get_input(t_minishell *ms)
{
	char	*input;
	char	*prompt;

	if (ms->ebt)
		clean_ebt(ms->ebt);
	ms->ebt = NULL;
	rl_bind_key('\t', handle_tab);
	prompt = create_prompt(ms);
	input = readline(prompt);
	free(prompt);
	if (input == NULL)
		return (NULL);
	if (input[0] == '\0')
	{
		free(input);
		return (ft_strdup(" "));
	}
	if (input[0] == EOF)
	{
		free(input);
		return (NULL);
	}
	if (input[0] != '\0')
		ms_append_history(ms, input);
	return (input);
}

int	handle_input(t_minishell *ms, char *input)
{
	t_lexer	*lex;
	t_ebt	*parser;
	t_list	*node;

	node = NULL;
	if (check_spaces_str(input))
	{
		free(input);
		return (1);
	}
	lex = lexer(input);
	if (!lex)
	{
		ft_printf("lexer error\n");
		free(input);
		return (1);
	}
	free(input);
	expander(ms, lex, node);
	parser = parse(ms, lex);
	free_lexer(lex);
	if (!parser)
		return (1);
	ms->ebt = parser;
	return (1);
}
