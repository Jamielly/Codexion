/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   time.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jamsilva <jamsilva@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 18:45:40 by jamsilva          #+#    #+#             */
/*   Updated: 2026/12/22 19:36:31 by jamsilva         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

// Essa tem que ser a função pra pegar o tempo atual em ms e calcular o timestamp relativo ao inicio da simulação

//Tempo e espera precisa
//A função smart_sleep dorme em fatias curtas (500 µs)
//Verificando continuamente se a simulação aprou. Isso tem que evitar a thread travar em um 'usleep' longo depois que alguém já entrou em
//burnout e ajuda a manter a detecção de esgotamento dentro da tolerancia de 10 ms e os tempos de compilação, depuração e refatoração próximos do esperado.

//Lembrei-me de da aula de microcontroladores:
//• µs → ms: divida por 1.000 (ex.: 500 µs = 0,5 ms).
//• ms → µs: multiplique por 1.000 (ex.: 1 ms = 1.000 µs).

#include "sys/time.h"
#include "unistd.h"
#include "codexion.h"

long	now_ms(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return ((tv.tv_sec * 1000) + (tv.tv_usec / 1000));
}

long	elapsed_ms(long start)
{
	return (now_ms() - start);
}

void	sleep_ms(t_sim *sim, long ms)
{
	long	start;

	start = now_ms();
	while (!is_stopped(sim) && elapsed_ms(start) < ms)
		usleep(500);
}
