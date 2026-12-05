/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: llepesqu <llepesqu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/05 17:10:13 by llepesqu          #+#    #+#             */
/*   Updated: 2026/12/02 20:27:52 by llepesqu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSING_H
#define PARSING_H

#include "libft.h"
#include "get_next_line_bonus.h"

typedef struct s_params t_params;

bool check_extension(char *file);
bool check_digits(char *ptr);
bool check_rgb_format(char **tab);
bool check_params(t_params *params);


bool parse_identifier(char *line, t_params *params, int index);
bool parse_color(char *line, t_params *params, int index);
bool parse_line(char *ptr, t_params *params);
bool parse_file(char *file, t_params *params);


#endif