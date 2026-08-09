/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   move_player.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: moouhida <moouhida@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/07 08:23:57 by moouhida          #+#    #+#             */
/*   Updated: 2025/04/10 09:46:21 by moouhida         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../ft_printf/ft_printf.h"
#include "so_long.h"

static int	you_win(t_map_data *map)
{
	ft_printf("moves: %d\n", ++map->moves);
	write(1, "You win !! congrats🎊🎊🎉\n", 33);
	cleanup(map);
	exit(0);
}

static void	ft_check_door(t_map_data *map)
{
	int	i;
	int	j;

	i = 0;
	j = 0;
	while (map->map[i][j])
	{
		while (map->map[i][j])
		{
			if (map->map[i][j] == 'E')
				return ;
			j++;
		}
		i++;
	}
	map->map[map->i_player][map->j_player] = 'E';
}

void	move_player(t_map_data *map, int move_x, int move_y)
{
	int	new_x;
	int	new_y;

	new_x = map->player_x + move_x;
	new_y = map->player_y + move_y;
	if (map->map[new_y][new_x] == '1')
		return ;
	if (map->map[new_y][new_x] == 'C')
	{
		map->collectibles--;
		map->map[new_y][new_x] = '0';
	}
	if (map->map[new_y][new_x] == 'E')
		if (map->collectibles == 0)
			you_win(map);
	map->map[map->player_y][map->player_x] = '0';
	map->player_x = new_x;
	map->player_y = new_y;
	ft_check_door(map);
	map->map[new_y][new_x] = 'P';
	map->moves++;
	ft_printf("moves: %d\n", map->moves);
}
