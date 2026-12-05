/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expander_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mmasitto <mmasitto@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/21 11:15:31 by mmasitto          #+#    #+#             */
/*   Updated: 2024/10/14 13:29:50 by mmasitto         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	exit_process(t_minishell *ms, t_token *token)
{
	free(token->value);
	token->type = WORD;
	token->value = ft_itoa(ms->last_exit_status);
}

static void	subst_exit_status(t_minishell *ms, char **value, int *i)
{
	char	*tmp;

	tmp = ft_itoa(ms->last_exit_status);
	substitute_str(value, *i, *i + 2, tmp);
	free(tmp);
	*i = 0;
}

static void	substitute_env_var(t_minishell *ms, char **value, int *i,
		int j)
{
	char	*env;

	env = ms_get_env(ms, (*value) + *i + 1);
	if (env == NULL)
		env = ft_strdup("");
	substitute_str(value, *i, *i + j + 1, env);
	free(env);
	*i = -1;
}

static void	process_dollar(t_minishell *ms, char **value, int *i)
{
	int	j;

	if (*i > 0 && (*value)[*i - 1] == '\\')
	{
		(*i)++;
		return ;
	}
	j = 1;
	while (ft_isalnum((*value)[*i + j]) || (*value)[*i + j] == '_'
			|| (*value)[*i + j] == '?')
	{
		if ((*value)[*i + j] == '?')
			break ;
		j++;
	}
	if (j == 1 && (*value)[*i + 1] == '?')
		subst_exit_status(ms, value, i);
	else if (j > 1)
		substitute_env_var(ms, value, i, j - 1);
	else
		(*i)++;
}

void	substitute_envs(t_minishell *ms, char **value)
{
	int	i;
	int	in_single_quotes;
	int	in_double_quotes;

	i = 0;
	in_single_quotes = 0;
	in_double_quotes = 0;
	while (*((*value) + i))
	{
		if ((*value)[i] == '\'' && !in_double_quotes)
		{
			in_single_quotes = !in_single_quotes;
			i++;
			continue ;
		}
		if ((*value)[i] == '"' && !in_single_quotes)
		{
			in_double_quotes = !in_double_quotes;
			i++;
			continue ;
		}
		if ((*value)[i] == '$' && (*value)[i + 1] != '\0' && !in_single_quotes)
			process_dollar(ms, value, &i);
		i++;
	}
}
