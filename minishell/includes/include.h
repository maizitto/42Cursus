/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   include.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mmasitto <mmasitto@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/23 12:50:34 by mmasitto          #+#    #+#             */
/*   Updated: 2024/10/01 21:13:33 by mmasitto         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef INCLUDE_H
# define INCLUDE_H

# include "structures.h"
# include "enum.h"
# include "minishell.h"
# include "../libs/ft_printf/ft_printf.h"
# include "../../libft/libft.h"
# include "get_next_line.h"

# define CWD_PATH_MAX 1024

# define ERR_ARGS "Error\nNO arguments accepted!!\n"

# include "stdbool.h"
# include <dirent.h>
# include <string.h>
# include <fcntl.h>
# include <limits.h>
# include <readline/history.h>
# include <readline/readline.h>
# include <stdarg.h>
# include <stddef.h>
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <stdint.h>

# include <signal.h>
# include <sys/ioctl.h>
# include <termios.h>
# include <unistd.h>

# include <dirent.h>
# include <stdlib.h>
# include <fcntl.h>
# include <sys/stat.h>
# include <sys/types.h>
# include <sys/wait.h>
# define PERMISSION_ERROR 2
# define FILE_NOT_FOUND_ERROR 1
# define PERMISSIONS_OK 0

# include <sys/stat.h>
# include <sys/types.h>
# include <sys/wait.h>

# define MAT_W 80
# define MAT_H 24

# define RESET_COLOR "\001\033[0m\002"
# define BLACK "\001\033[30m\002"
# define RED "\001\033[31m\002"
# define GREEN "\001\033[32m\002"
# define YELLOW "\001\033[33m\002"
# define BLUE "\001\033[34m\002"
# define MAGENTA "\001\033[35m\002"
# define CYAN "\001\033[36m\002"
# define LIGHT_GRAY "\001\033[37m\002"
# define DARK_GRAY "\001\033[90m\002"
# define LIGHT_RED "\001\033[91m\002"
# define LIGHT_GREEN "\001\033[92m\002"
# define LIGHT_YELLOW "\001\033[93m\002"
# define LIGHT_BLUE "\001\033[94m\002"
# define LIGHT_MAGENTA "\001\033[95m\002"
# define LIGHT_CYAN "\001\033[96m\002"

#endif