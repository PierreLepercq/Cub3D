/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   flood_fill.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lucas <lucas@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/24 15:36:02 by llepesqu          #+#    #+#             */
/*   Updated: 2026/12/19 04:36:41 by lucas            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3D.h"

// depuis la position du joueur
// → si la case est un mur ou déjà visitée, on stop
// → sinon on marque la case comme visitée
// → on appelle récursivement dans les 4 directions (haut, bas, gauche, droite)
// → à la fin on vérifie que toutes les cases accessibles ont été visitées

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
		cpy[i] = ft_strdup(params->map[i]);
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

// PADDING a faire, flood_fill doit retourner error si je reach un espace depuis le joueur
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

// int	check_fill(char **map)
// {
// 	int	i;

// 	i = 0;
// 	while (map[i])
// 	{
// 		if (ft_strchr(map[i], 'E') || ft_strchr(map[i], 'C'))
// 			return (1);
// 		i++;
// 	}
// 	return (0);
// }

//enum e_error	check_solvable(t_game *game)
//{
//	char	**map_copy;
//	int		unsolvable;
//
//	map_copy = copy_map(&game->params);
//	if (!map_copy)
//		return (ERR_SYS);
//	flood_fill(map_copy, &game->params,
//		(int)game->player.pos.x, (int)game->player.pos.y);
//	//unsolvable = check_fill(map_copy);
//	unsolvable = 0;
//	ft_free_tab(map_copy);
//	return (unsolvable);
//}
