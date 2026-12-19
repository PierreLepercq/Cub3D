/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   flood_fill.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: llepesqu <llepesqu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/24 15:36:02 by llepesqu          #+#    #+#             */
/*   Updated: 2026/12/19 20:56:06 by llepesqu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3D.h"

// depuis la position du joueur
// → si la case est un mur ou déjà visitée, on stop
// → sinon on marque la case comme visitée
// → on appelle récursivement dans les 4 directions (haut, bas, gauche, droite)
// → à la fin on vérifie que toutes les cases accessibles ont été visitées
char *padding(char *line, int map_width)
{
	int len;
	char *buff;
	
	len = ft_strlen(line);
	buff = malloc(sizeof(char) * (map_width + 1));
	if (!buff)
		return (NULL);
	ft_memcpy(buff, line, len);
	ft_memset(buff + len, ' ', map_width - len);
	buff[map_width] = '\0';
	return (buff);
}

char	**copy_map(t_params *params)
{
	char	**cpy;
	int		i;

	i = 0;
	cpy = malloc(sizeof(char *) * (params->map_height + 1));
	if (!cpy)
		return (NULL);
	while (i < params->map_height)
	{
		cpy[i] = padding(params->map[i], params->map_width);
		if (!cpy[i])
		{
			while (i > 0)
				free(cpy[--i]);
			free(cpy);
			return (NULL);
		}
		i++;
	}
	cpy[i] = NULL;
	return (cpy);
}

int	flood_fill(char **map, t_params *params, int x, int y)
{
	if (x < 0 || y < 0 || y >= params->map_height || x >= params->map_width || map[y][x] == ' ')
		return (1);
	if (map[y][x] == '1' || map[y][x] == 'V')
		return (0);
	map[y][x] = 'V';
	return (flood_fill(map, params, x + 1, y) || 
		flood_fill(map, params, x, y + 1) ||
		flood_fill(map, params, x - 1, y) ||
		flood_fill(map, params, x, y - 1));
}

enum e_error	check_solvable(t_game *game)
{
	char	**map_copy;
	int		unsolvable;

	map_copy = copy_map(&game->params);
	if (!map_copy)
		return (ERR_SYS);
	unsolvable = flood_fill(map_copy, &game->params,
		(int)game->player.pos.x, (int)game->player.pos.y);
	ft_free_tab(map_copy);
	if (unsolvable)
		return (ERR_MAP);
	return (ERR_NONE);
}
