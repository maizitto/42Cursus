/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   enum.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mmasitto <mmasitto@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/23 12:49:56 by mmasitto          #+#    #+#             */
/*   Updated: 2024/09/21 11:54:43 by mmasitto         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef ENUM_H
# define ENUM_H

# include "include.h"

typedef enum e_char_type
{
	CHAR_SPACE,
	CHAR_PARENTHESIS,
	CHAR_DOLLAR,
	CHAR_QUOTE,
	CHAR_OPERATOR,
	CHAR_OTHER
}	t_char_type;

typedef enum e_ebt_op
{
	EBT_OP_OR,
	EBT_OP_AND,
	EBT_OP_PIPE,
	EBT_OP_COMMAND,
	EBT_OP_SUBSHELL,
	EBT_OP_SEMICOLON,
	EBT_OP_COMMAND_SUBS,
}					t_ebt_op;

typedef enum e_redir_types
{
	RT_STDIN,
	RT_STDOUT,
	RT_STDERR,
	RT_HEREDOC,
	RT_WRITE,
	RT_APPEND,
	RT_READ,
}					t_red_type;

typedef enum e_token_type
{
	WORD, /* parola */
	O_PARENTHESES, /* (, [, { */
	C_PARENTHESES, /* ), ], } */
	DOT, /* . */
	SEMICOLON, /* ; */
	COLON, /* : */
	COMMA, /* , */
	MARK, /* ? e ! */
	DOUBLE_Q, /* " */
	SINGLE_Q, /* ' */
	OPERATORS, /* - e + */
	N_LINE, /* \n */
	BSLASH, /* \ */
	TILDE,
	AND, /* & */
	DAND, /* && */
	PIPE, /* | */
	OR, /* || */
	EXIT_STATUS, /* $? */
	CMD_SUB, /* dollaro + parentesi */
	DOLLAR, /* dollaro + parola che lo segue */
	OUT_APPEND, /* > e >> */
	IN, /* < */
	HEREDOC, /* << */
	INSTRUCTION, /* set e unset */
	GLOB, /* asterisco + parola che lo segue e che lo precede */
	END_OF_FILE,
	O_BRACKETS, /* ( */
	C_BRACKETS, /* ) */
	O_CURLY, /* { */
	C_CURLY, /* } */
	O_SQUARE, /* [ */
	C_SQUARE, /* ] */
	O_ANGLE_BRACKET, /* > */
	C_ANGLE_BRACKET, /* < */
	O_DANGLE_BRACKET, /* << */
	C_DANGLE_BRACKET, /* >> */
}					t_token_type;

#endif