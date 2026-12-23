/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jamsilva <jamsilva@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 18:50:37 by jamsilva          #+#    #+#             */
/*   Updated: 2026/12/23 14:30:34 by jamsilva         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

// Aqui é o parsing e alocação
// Validar os 8 argumentos na ordem exata:
// `número_de_codificadores`, `tempo_até_esgotamento`, `tempo_para_compilar`, `tempo_para_depurar`, `tempo_para_refatorar`, `número_de_compilações_necessárias`, `tempo_de_resfriamento_do_dongle` e `agendador`

//Validar os 8 argumentos na ordem esatat, aplicando as travas obrigatórias e alocar tudo dentro das structs que to fazendo

// as travas: num de codificadores - tem que ser pelo menos 1
// num de compilacoes necessaria - number of compiles requised - deve ser pelo menos 1 (com 0, todos ja teriam cumprido a meta de inicialização e a simualcao pararia imediatamente)
// agendados - fifo ou edf

#include "stdlib.h"
#include "string.h"
#include "codexion.h"

static int	parse_sched(t_sim *sim, const char *arg)
{
	if (strcmp(arg, "fifo") == 0)
		sim->sched = SCHED_FIFO;
	else if (strcmp(arg, "edf") == 0)
		sim->sched = SCHED_EDF;
	else
		return (1);
	return (0);
}

static int	parse_args(t_sim *sim, int argc, char **argv)
{
	long	val;

	if (argc != 9)
		return (1);
	if (parse_long(argv[1], &val) || val < 1)
		return (1);
	sim->num_coders = (int)val;
	if (parse_long(argv[2], &sim->time_to_burnout))
		return (1);
	if (parse_long(argv[3], &sim->time_to_compile))
		return (1);
	if (parse_long(argv[4], &sim->time_to_debug))
		return (1);
	if (parse_long(argv[5], &sim->time_to_refactor))
		return (1);
	if (parse_long(argv[6], &val) || val < 1)
		return (1);
	sim->compiles_required = (int)val;
	if (parse_long(argv[7], &sim->dongle_cooldown))
		return (1);
	return (parse_sched(sim, argv[8]));
}

static int	init_dongles(t_sim *sim)
{
	int	i;

	sim->dongles = calloc(sim->num_coders, sizeof(t_dongle));
	if (!sim->dongles)
		return (1);
	i = 0;
	while (i < sim->num_coders)
	{
		sim->dongles[i].id = i + 1;
		sim->dongles[i].queue = malloc(sizeof(t_waiter) * sim->num_coders);
		if (!sim->dongles[i].queue)
			return (1);
		if (pthread_mutex_init(&sim->dongles[i].mutex, NULL) != 0)
			return (1);
		if (pthread_cond_init(&sim->dongles[i].cond, NULL) != 0)
			return (1);
		i++;
	}
	return (0);
}

static int	init_coders(t_sim *sim)
{
	int	i;

	sim->coders = calloc(sim->num_coders, sizeof(t_coder));
	if (!sim->coders)
		return (1);
	i = 0;
	while (i < sim->num_coders)
	{
		sim->coders[i].id = i + 1;
		sim->coders[i].sim = sim;
		sim->coders[i].left = &sim->dongles[i];
		sim->coders[i].right = &sim->dongles[(i + 1) % sim->num_coders];
		if (pthread_mutex_init(&sim->coders[i].meal_mutex, NULL) != 0)
			return (1);
		i++;
	}
	return (0);
}

int	init_sim(t_sim *sim, int argc, char **argv)
{
	memset(sim, 0, sizeof(t_sim));
	if (parse_args(sim, argc, argv) != 0)
		return (1);
	if (pthread_mutex_init(&sim->stop_mutex, NULL) != 0)
		return (1);
	if (pthread_mutex_init(&sim->log_mutex, NULL) != 0)
	{
		pthread_mutex_destroy(&sim->stop_mutex);
		return (1);
	}
	if (init_dongles(sim) != 0 || init_coders(sim) != 0)
	{
		cleanup_sim(sim);
		return (1);
	}
	return (0);
}
