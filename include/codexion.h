<<<<<<< HEAD
/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jamsilva <jamsilva@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 21:31:33 by jamsilva          #+#    #+#             */
/*   Updated: 2026/12/20 21:03:58 by jamsilva         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include <pthread.h>
# include <stdbool.h>
# include <stdint.h> //acho que nao precisa(fazer mais testes!)

typedef struct s_sim    t_sim; //essa declaração antecipada avisa o compilador que o tipo t_sim existe. sem isso o comp falha.

typedef enum e_sched //esse define a politica de escalonamento da fila de espera dos dongles (sao dois).
{
    SCHED_FIFO,
    SCHED_EDF //Earliest Deadline First(prioriza quem está mais perto do burnout)
}   t_sched;
//outra nota: na leitura da linha de comando (argv), apenas as strings "fifo" e "edf" devem ser aceitos e convertidas para esse enum.

typedef struct s_waiter //representa um programador esperando na fila de um dongle
{
    int     coder_id; //ident quem esta na fila
    long    deadline_ms; //prazo limite(usado para ordenar/escolher o proximo no modo SCHED_EDF)
}   t_waiter;

typedef struct s_dongle //representa cada recurso compartilhado (analogia dos garfos na mesa circular)
{
    int     id; //ident do dongle
    bool    in_use; // indica se algum coder esta segurando o dongle no momento
    long    available_at_ms; //timestamp em que o dongle termina o cooldown e pode ser pego novamente
    pthread_mutex_t    mutex; //tem que garantir acesso exclusivo ap estado interno desse dongle (sem race condition nem duplicar posse)
    pthread_cond_t      cond; //variavel de cond p acordar quem ta esperando quando o dongle for librado ou o cooldwon acabar
    t_waiter    *queue; //array dinamico (nao são lista encadeada)
    int     queue_len;
}   t_dongle;

typedef struct s_coder //representa cada programador (cada thread)
{
    int     id; //num identificador do coder
    pthread_t   thread; // handle da thread POSIX desse coder
    int     compiles_done; // contador de compilações concluídas (comparado com o numero obrigatorio p/ saber se ele terminou
    long    last_compile_ms; //timetamp da ultima compilação, usado pelo monitorp detectar burnout dentro de 10ms (corrigir o typo para last_compile_ms)
    pthread_mutex_t meal_mutex; //protege a leitura e escrita concorrente de last_compile_ms e compiles_done entre a thread do coder e a thread monitora
    t_dongle    *left; //ponteiro p os dois dongles q o coder precisa pegar p compilar (garfos na mesa circular)
    t_dongle    *right;
    t_sim       *sim; // ponteiro de volta p a struct central t_sim, permitindo acessar tempos, flag de parad e mutexes sem usar variaveis globais
}   t_coder;

struct s_sim // a struc central da simulação, passada por ponteiro p todo mundo
{
    // 8 parametros da linha de comando
    int num_coders;
    long    time_to_burnout;
    long    time_to_compile;
    long    time_to_debug;
    long    time_to_refactor;
    int     compiles_required;
    long    dongle_cooldown;
    t_sched sched; 
    //controle de tempo e parada
    long    start_time_ms; // instante zero da simulação p calcular os logs relativos
    bool    stop; // falg q sinzaliza o fim da simulação (burnout ou todos completaram as compilações)
    // muxetes de simulação (esse é dentro da struct nunca como globais)
    pthread_mutex_t stop_mutex; // rpotege a leitura e escrita da flag stop
    pthread_mutex_t log_mutex; // garante q nenhuma linha de log saia intercalada no terminal
    // arrys alocados dinamicamente
    t_dongle        *dongles; //vetor com todos os num_coders dongles
    t_coder         *coders; //vetor com todos os num_coders coders
};

#endif

=======
/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jamsilva <jamsilva@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 21:31:33 by jamsilva          #+#    #+#             */
/*   Updated: 2026/12/20 21:03:58 by jamsilva         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include <pthread.h>
# include <stdbool.h>
# include <stdint.h> //acho que nao precisa(fazer mais testes!)

typedef struct s_sim    t_sim; //essa declaração antecipada avisa o compilador que o tipo t_sim existe. sem isso o comp falha.

typedef enum e_sched //esse define a politica de escalonamento da fila de espera dos dongles (sao dois).
{
    SCHED_FIFO,
    SCHED_EDF //Earliest Deadline First(prioriza quem está mais perto do burnout)
}   t_sched;
//outra nota: na leitura da linha de comando (argv), apenas as strings "fifo" e "edf" devem ser aceitos e convertidas para esse enum.

typedef struct s_waiter //representa um programador esperando na fila de um dongle
{
    int     coder_id; //ident quem esta na fila
    long    deadline_ms; //prazo limite(usado para ordenar/escolher o proximo no modo SCHED_EDF)
}   t_waiter;

typedef struct s_dongle //representa cada recurso compartilhado (analogia dos garfos na mesa circular)
{
    int     id; //ident do dongle
    bool    in_use; // indica se algum coder esta segurando o dongle no momento
    long    available_at_ms; //timestamp em que o dongle termina o cooldown e pode ser pego novamente
    pthread_mutex_t    mutex; //tem que garantir acesso exclusivo ap estado interno desse dongle (sem race condition nem duplicar posse)
    pthread_cond_t      cond; //variavel de cond p acordar quem ta esperando quando o dongle for librado ou o cooldwon acabar
    t_waiter    *queue; //array dinamico (nao são lista encadeada)
    int     queue_len;
}   t_dongle;

typedef struct s_coder //representa cada programador (cada thread)
{
    int     id; //num identificador do coder
    pthread_t   thread; // handle da thread POSIX desse coder
    int     compiles_done; // contador de compilações concluídas (comparado com o numero obrigatorio p/ saber se ele terminou
    long    last_compile_ms; //timetamp da ultima compilação, usado pelo monitorp detectar burnout dentro de 10ms (corrigir o typo para last_compile_ms)
    pthread_mutex_t meal_mutex; //protege a leitura e escrita concorrente de last_compile_ms e compiles_done entre a thread do coder e a thread monitora
    t_dongle    *left; //ponteiro p os dois dongles q o coder precisa pegar p compilar (garfos na mesa circular)
    t_dongle    *right;
    t_sim       *sim; // ponteiro de volta p a struct central t_sim, permitindo acessar tempos, flag de parad e mutexes sem usar variaveis globais
}   t_coder;

struct s_sim // a struc central da simulação, passada por ponteiro p todo mundo
{
    // 8 parametros da linha de comando
    int num_coders;
    long    time_to_burnout;
    long    time_to_compile;
    long    time_to_debug;
    long    time_to_refactor;
    int     compiles_required;
    long    dongle_cooldown;
    t_sched sched; 
    //controle de tempo e parada
    long    start_time_ms; // instante zero da simulação p calcular os logs relativos
    bool    stop; // falg q sinzaliza o fim da simulação (burnout ou todos completaram as compilações)
    // muxetes de simulação (esse é dentro da struct nunca como globais)
    pthread_mutex_t stop_mutex; // rpotege a leitura e escrita da flag stop
    pthread_mutex_t log_mutex; // garante q nenhuma linha de log saia intercalada no terminal
    // arrys alocados dinamicamente
    t_dongle        *dongles; //vetor com todos os num_coders dongles
    t_coder         *coders; //vetor com todos os num_coders coders
};

#endif
>>>>>>> f0e7fee (Initial commit: codexion geader, time and utils)
