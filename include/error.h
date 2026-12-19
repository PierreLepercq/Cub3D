/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: llepesqu <llepesqu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 18:37:22 by llepesqu          #+#    #+#             */
/*   Updated: 2026/12/19 19:40:43 by llepesqu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef ERROR_H
#define ERROR_H

enum e_error { // TO EXTEND
    ERR_NONE,
    ERR_DEFAULT,
    ERR_SYS,
    ERR_NO_F,
    ERR_EMPTY_PATH,
    ERR_FILE,
    ERR_EMPTY,
    ERR_UNKN,
    ERR_ID,
    ERR_DOUBLE,
    ERR_COL_1,//ft_error("Not a rgb format: colors must be decimal"),
    ERR_COL_2,//ft_error("Not a rgb format: more or less than 3 colors specified"), 
    ERR_COL_3,//ft_error("Not a rgb format: must be {[0;255],[0;255],[0;255]}"), 
    ERR_NO_MAP,
    ERR_MAP,
    ERR_NO_PARAM,
    ERR_MLX
};

void print_error(enum e_error);

#endif