/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: llepesqu <llepesqu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/05 17:10:13 by llepesqu          #+#    #+#             */
/*   Updated: 2026/12/01 21:56:45 by llepesqu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSING_H
#define PARSING_H

#include "libft.h"
#include "get_next_line_bonus.h"

typedef struct s_params t_params;

int check_extension(char *file);
int check_digits(char *ptr);
int check_rgb_format(char **tab);
bool check_params(t_params *params);


int parse_identifier(char *line, t_params *params, int index);
int parse_color(char *line, t_params *params, int index);
void parse_file(char *file, t_params *params);


#endif