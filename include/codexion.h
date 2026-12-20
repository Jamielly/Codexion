/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jamsilva <jamsilva@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 21:31:33 by jamsilva          #+#    #+#             */
/*   Updated: 2026/12/20 15:29:45 by jamsilva         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include <pthread.h>
# include <stdbool.h>
# include <stdint.h>

typedef struct s_sim    t_sim;

typedef enum e_sched
{
    SCHED_FIFO,
    SCHED_EDF
}   t_sched;

typedef struct s_waiter
{
    int     coder_id;
    long    deadline_ms;
}   t_waiter;

typedef struct s_dongle
{
    int     id;
    bool    in_use;
    long    available_at_ms;
    pthread_mutex_t    mutex;
    pthread_cond_t      cond;
    t_waiter    *queue;
    int     queue_len;
}   t_dongle;

typedef struct s_coder
{
    int     id;
    pthread_t   thread;
    int     compiles_done;
    long last_complie_ms;
    pthread_mutex_t meal_mutex;
    t_dongle    *left;
    t_dongle    *right;
    t_sim       *sim;
}   t_coder;

struct s_sim
{
    int num_coders;
    long    time_to_burnout;
    long    time_to_compile;
    long    time_to_debug;
    long    time_to_refactor;
    int     compiles_requised;
    long    dongle_cooldown;
    t_sched sched;
    long    start_time_ms;
    bool    stop;
    pthread_mutex_t stop_mutex;
    pthread_mutex_t log_mutex;
    t_dongle        *dongles;
    t_coder         *coders;
};

#endif

struct s_ typedef 
t_sched(enum t_sched)
SCHED_FIFO, SCHED_EDF (lembrando que as entradas só sao aceitos "fifo" ou "edf")

t_dongle(struct s_dongle) - representa cada recurso compartilhado
pthread_mutex_t e uma pthread_cond_t - p controle de acesso exclusivo (sem duplicar meus dongles)
a fila de espera do dongle(lista encadeada de programadores esperando os IDS/prados deles)

t_coder(struct s_coder)
representa cada programador
pthread_t thread, id, contador compiles_done (p comparar com number_of_compiles_required e last_complie_ms) - p detectar burnout dentro de 10ms

ponteiros p dois dongles que ele precisa pegar (left_dongle, right_dongle) - analogia dos dois garfos

ponteiro de volta p a struct principal(é uma fila circular, uma mesa de filosofo usando dois garfos para comer um unico prato de macarrao)
-> (t_sim *sim) - isso acessa tempos e mutexes sem usar globais

t_sim (struct s_sim) - a struct central passada por ponteiro para todo mundo:
ela tem 8 parametros da linha de comando: num_coders, time_to_burnout, time_to_compile, time_to_debug,
time_to_refactor, compiles_required, dongle_cooldown, sched.

start_time_ms - e a flag de parada (stop)

mutexes globais de simulação - alocados dentro da struct, NUNCA como variaveis globais - log_mutex p/ garantir que nenhuma linha de log saia intercalada e stop_mutex/state_mutex.
os arrays t_dongle *dongles e t_coder *coders.

