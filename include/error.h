/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: llepesqu <llepesqu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 18:37:22 by llepesqu          #+#    #+#             */
/*   Updated: 2026/12/05 21:32:24 by llepesqu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef ERROR_H
#define ERROR_H

enum e_error { // TO EXTEND
    ERR_NONE,
    ERR_DEFAULT,
    ERR_SYS,
    ERR_NO_F,
    ERR_FILE,
    ERR_EMPTY,
    ERR_UNKN,
    ERR_ID,
    ERR_COL_1,
    ERR_COL_2,
    ERR_COL_3,
    ERR_NO_MAP
};

void print_error(enum e_error);

#endif