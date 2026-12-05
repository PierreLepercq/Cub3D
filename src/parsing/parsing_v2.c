/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_v2.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: llepesqu <llepesqu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/16 13:46:58 by llepesqu          #+#    #+#             */
/*   Updated: 2026/12/05 21:36:35 by llepesqu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3D.h"
#include "parsing.h"

bool check_extension(char *file)
{
	size_t len;
	size_t extension_len;

	extension_len = ft_strlen(FILENAME_EXTENSION);
	len = ft_strlen(file);
	if (len <= extension_len || 
		ft_strncmp(file + (len - extension_len), FILENAME_EXTENSION, extension_len))
		return (FAILURE);
	return (SUCCESS);
}

bool get_index(const char **id, char *ptr, int nb_elem, int *index)
{
	int i;
	int len;
	
	i = 0;
	while (i < nb_elem)
	{	
		len = ft_strlen(id[i]);
		if (!ft_strncmp(ptr, id[i], len) && ft_isspace(*(ptr + len)))
		{
			*index = i;
			return (SUCCESS);
		}
		i++;
	}
	return (FAILURE);
}

bool parse_identifier(char *line, t_params *params, int index)
{
	char *tmp;
	
	line = ft_skip_spaces(line);
	if (!params->walls[index].path)
	{
		tmp = ft_strtrim(line, " \t\n");
		if (*tmp == '\0')
		{
			free(tmp);
			return (ft_error("Empty path"));
		}
		params->walls[index].path = tmp;
		return (SUCCESS);
	}
	else
	{
		ft_error("param has already been assigned.");
		return (FAILURE);
	}
}

bool check_digits(char *ptr)
{
	unsigned int i;

	i = 0;
	while (ft_isdigit(ptr[i]) || ptr[i] == ',')
		i++;
	if (*ft_skip_spaces(ptr+i))
		return (FAILURE);
	return (SUCCESS);
}

bool check_rgb_format(char **tab)
{
	int i;
	int tmp;

	i = 0;
	while (tab[i])
	{
		tmp = ft_atoi(tab[i]);
		if (tmp < 0 || tmp > 255)
			return (FAILURE);
		i++;
	}
	return (SUCCESS);
}

bool parse_color(char *line, t_params *params, int index)
{
	char **tmp;

	if (params->color_set[index])
	{
		ft_error("param has already been assigned.");
		return (FAILURE);
	}
	line = ft_skip_spaces(line);
	if (!check_digits(line))
		return (ft_error("Not a rgb format: colors must be decimal"));
	if (ft_count_words(line, ',') != 3)
		return (ft_error("Not a rgb format: more or less than 3 colors specified"));
	tmp = ft_split(line, ',');
	if (!tmp)
		return (ft_error("split failed"));
	if (!check_rgb_format(tmp))
	{
		ft_free_tab(tmp);
		return (ft_error("Not a rgb format: must be {[0;255],[0;255],[0;255]}"));
	}
	params->colors[index] = argb(0, (unsigned char)ft_atoi(tmp[0]), (unsigned char)ft_atoi(tmp[1]), (unsigned char)ft_atoi(tmp[2]));
	params->color_set[index] = true;
	ft_free_tab(tmp);
	return (SUCCESS);
}

bool parse_line(char *ptr, t_params *params)
{
	static const char *id[ID_COUNT] = {"NO", "SO", "WE", "EA"};
	static const char *colors[COLOR_COUNT] = {"F", "C"};
	int index;

	if (get_index(id, ptr, ID_COUNT, &index))
		return(parse_identifier(ptr + ft_strlen(id[index]), params, index));
	else if (get_index(colors, ptr, COLOR_COUNT, &index))
		return(parse_color(ptr + ft_strlen(colors[index]), params, index));
	else
		return (FAILURE);
}

bool check_params(t_params *params)
{
	int i;

	i = 0;
	while (i < COLOR_COUNT)
	{
		if (!params->color_set[i])
			return (FAILURE);
		i++;
	}
	i = 0;
	while (i < ID_COUNT)
	{
		if (!params->walls[i].path)
			return (FAILURE);
		i++;
	}
	return (SUCCESS);
}

int count_until_eof(int fd)
{
	char *line;
	int i;
	
	i = 0;
	while(1)
	{
		errno = 0;
		line = get_next_line(fd);
		if (!line)
		{
			if (errno)
				i = -1;
			break;
		}
		i++;
		free(line);
	}
	return (i);
}

int count_lines(char *file)
{
	int fd;
	int i;

	fd = open(file, O_RDONLY);
	if(fd < 0)
		return (-1);
	i = count_until_eof(fd);
	close(fd);
	return (i);
}

enum e_error expect_eof(int fd)
{
	char *line;
	
	errno = 0;
	line = get_next_line(fd);
	if (line)
	{
		free(line);
		if (count_until_eof(fd) == -1)
			return (ERR_SYS);
		return (ERR_FILE);
	}
	if (errno)
		return (ERR_SYS);
	return (ERR_NONE);
}

enum e_error fill_lines(int fd, char **lines, int n)
{
	int i;

	i = 0;
	while (i < n)
	{
		errno = 0;
		lines[i] = get_next_line(fd);
		if (!lines[i])
		{
			if (errno)
				return (ERR_SYS);
			return (ERR_FILE);
		}
		i++;
	}
	lines[i] = NULL;
	return (expect_eof(fd));
}

enum e_error file_to_tab(char *file, char ***file_data)
{
	int n;
	int fd;
	enum e_error err;

	*file_data = NULL;
	n = count_lines(file);
	if (n == -1)
		return (ERR_SYS);
	if (n == 0)
		return (ERR_EMPTY);
	*file_data = malloc(sizeof(char *) * (n + 1));
	if (!*file_data)
		return (ERR_SYS);
	fd = open(file, O_RDONLY);
	if (fd < 0)
		return (ERR_SYS);
	err = fill_lines(fd, *file_data, n);
	close(fd);
	if (err)
	{
		ft_free_tab(*file_data);
		*file_data = NULL;
	}
	return (err);
}

enum e_error parse_elements(t_parsing *data)
{
	// agit sur data->lines[i] tant que not_map()
	// 	if (!*ft_skip_spaces(lines[i]))
			// continue/break;
	// 	- si qqch -> id de ce param valid ? -> param deja rempli ? -> argument du param valid ?
	// check_params
	// if (!lines[i])
	// 	return (ERR_NO_MAP);
	// set data->map_line = i;

	// return any error along the way nettoyage dans l'appelant
}

enum e_error parse_file(char *file, t_parsing *data) // le premier, il va aller dans main
{
	enum e_error err;
	
	err = file_to_tab(file, &data->lines);
	if (!err)
		err = parse_elements(data);
	return (err);
}

//   - parse_file n'est plus à jour : elle ouvre encore un fd et le passe à file_to_tab, qui attend maintenant un nom de fichier. Il
//     faut aussi retirer l'open, le close et le ft_puterror.
//   - Réécrire parse_elements : elle doit parcourir lines et non plus le fd, compter jusqu'à 6 éléments, puis renvoyer l'index de
//     début de map.
//   - parse_line : distinguer « ce n'est pas un identifiant » de « identifiant invalide », pour ne pas afficher deux messages
//     d'erreur.
//   - Une struct qui contient lines et params, avec une seule fonction de nettoyage pour les erreurs comme pour la fin normale.
//   - ft_atoi : limiter le nombre de chiffres par composante RGB.
//   - Cosmétique : get_index renvoie un bool avec SUCCESS et FAILURE

//   - Ce qu'elle contient : lines, params (chemins des textures, couleurs), puis plus tard l'index de début de map, la map et la
//     position du joueur.
//   - Elle démarre à zéro : avec un ft_bzero au départ, tout ce qui n'a pas encore été rempli vaut NULL, et free(NULL) ne fait rien.
//   - Donc une seule fonction de nettoyage qui libère tout sans condition : elle marche quel que soit le moment de l'échec, et ça
//     marche parce que tu remets à NULL ce que tu libères.
//   - Les fonctions de parsing ne libèrent plus rien elles-mêmes : elles renvoient FAILURE, et c'est le niveau le plus haut qui
//     appelle le nettoyage. Tu n'as plus de free dans chaque branche d'erreur.
//   - La question de propriété à trancher : lines ne sert que pendant le parsing, alors que les chemins et la map servent au jeu. En
//     cas de succès, tu libères seulement lines et le reste passe au jeu. En cas d'échec, tu libères tout.

//   - Le point commun : un numéro par type d'erreur, plus une table qui donne le message de chaque numéro, comme le fait strerror.
//   - La différence : errno est une variable globale que n'importe quel appel peut écraser, alors que ton code est renvoyé
//     directement et ne peut pas être perdu en route.
//   - Pour être cohérent : un tableau de messages indexé par l'enum, à côté de la définition de l'enum, et une seule fonction
//     d'affichage chez le propriétaire.
//   - Les erreurs système : un code du genre « erreur système », et le propriétaire affiche strerror(errno) immédiatement, avant
//     qu'un autre appel n'écrase errno.