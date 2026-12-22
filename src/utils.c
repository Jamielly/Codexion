/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jamsilva <jamsilva@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 18:47:16 by jamsilva          #+#    #+#             */
/*   Updated: 2026/12/22 19:41:53 by jamsilva         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

// Conversão segura de string pra numero (rejeitando letras, negativos ou overflow)
// Função de log serializado usando log_mutex da t_sim(garantindo que nenhuma linha saia intercalada na msm linha sob concorrencia e que nao seja impresso oq se esgota)
// Aqui tenho que limpar a memoria (cleanuo) p/ destruir mutexes e liberar toda a memoria alocada no heap

#include "limits.h"
#include "stdio.h"
#include "stdlib.h"
#include "codexion.h"

bool	is_stopped(t_sim *sim)
{
	bool	stopped;

	pthread_mutex_lock(&sim->stop_mutex);
	stopped = sim->stop;
	pthread_mutex_unlock(&sim->stop_mutex);
	return (stopped);
}

void	set_stop(t_sim *sim, bool stop)
{
	pthread_mutex_lock(&sim->stop_mutex);
	sim->stop = stop;
	pthread_mutex_unlock(&sim->stop_mutex);
}

int	parse_long(const char *str, long *out)
{
	long	value;
	int		i;

	if (!str || !*str)
		return (1);
	value = 0;
	i = 0;
	while (str[i] >= '0' && str[i] <= '9')
	{
		if (value > (INT_MAX - (str[i] - '0')) / 10)
			return (1);
		value = value * 10 + (str[i] - '0');
		i++;
	}
	if (str[i] != '\0')
		return (1);
	*out = value;
	return (0);
}

void	print_log(t_sim *sim, int id, const char *msg, bool force)
{
	long	timestamp;

	pthread_mutex_lock(&sim->log_mutex);
	if (!is_stopped(sim) || force)
	{
		timestamp = elapsed_ms(sim->start_time_ms);
		printf("%ld %d %s\n", timestamp, id, msg);
	}
	pthread_mutex_unlock(&sim->log_mutex);
}

void	cleanup_sim(t_sim *sim)
{
	int	i;

	if (sim->dongles)
	{
		i = 0;
		while (i < sim->num_coders)
		{
			pthread_mutex_destroy(&sim->dongles[i].mutex);
			pthread_cond_destroy(&sim->dongles[i].cond);
			free(sim->dongles[i].queue);
			i++;
		}
		free(sim->dongles);
	}
	if (sim->coders)
	{
		i = 0;
		while (i < sim->num_coders)
			pthread_mutex_destroy(&sim->coders[i++].meal_mutex);
		free(sim->coders);
	}
	pthread_mutex_destroy(&sim->stop_mutex);
	pthread_mutex_destroy(&sim->log_mutex);
}
