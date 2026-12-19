/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: llepesqu <llepesqu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/05 17:10:13 by llepesqu          #+#    #+#             */
/*   Updated: 2026/12/19 21:03:44 by llepesqu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSING_H
#define PARSING_H

#include "libft.h"
#include "get_next_line_bonus.h"
#include "error.h"

typedef struct s_game t_game;

enum e_identifier {
    NO, // vaut 0 par défaut
    SO,  // vaut 1
    WE,   // vaut 2
	EA,
	ID_COUNT
};

enum e_surfaces {
	F,
	C,
	COLOR_COUNT
};

typedef struct s_texture
{
	char		*path;
	void		*img;
	int			height;
	int			width;
}				t_texture;

typedef struct s_map
{
	char		**map;
	int			map_width;
	int			map_height;
}				t_map;

typedef struct s_params
{
	char		**map; // possible t_map
	int			map_width;
	int			map_height;
	t_color		colors[COLOR_COUNT];
	t_texture	walls[ID_COUNT];
	bool		color_set[COLOR_COUNT];

}	t_params;

typedef struct s_parsing
{
    char **lines;
    t_params params;
    int map_line;
} t_parsing;

enum e_error parse_file(char *file, t_parsing *data);
int	flood_fill(char **map, t_params *params, int x, int y);
enum e_error	check_solvable(t_game *game);
char	**copy_map(t_params *params);

#endif