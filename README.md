*This project has been created as part of the 42 curriculum by jamsilva.*

LINK anotações: https://dontpad.com/codexionjammy

# Codexion

O projeto **Codexion** é um desafio de programação concorrente em **C**. Ele é uma evolução do clássico problema dos filósofos (*Dining Philosophers*): múltiplos programadores (threads) competem por recursos compartilhados limitados (dongles) para realizar ciclos de compilação, depuração e refatoração antes de atingirem o esgotamento (*burnout*).

## Estrutura das pastas

```text
codexion/
├── Makefile             # Regras: all, $(NAME), clean, fclean, re
├── README.md            # Obrigatório na raiz com seções específicas
├── include/             # Arquivos de cabeçalho (.h)
│   └── codexion.h       # Structs principais, protótipos e defines
└── src/                 # Código-fonte (.c)
    ├── main.c           # Ponto de entrada e parse dos argumentos da CLI
    ├── init.c           # Inicialização de dados, mutexes e dongles
    ├── time.c           # Funções de timestamp (ms) e usleep preciso
    ├── routine.c        # Ciclo de vida da thread do programador
    ├── dongles.c        # Lógica de aquisição, resfriamento e liberação
    ├── scheduler_fifo.c # Política de agendamento FIFO
    ├── scheduler_edf.c  # Política de agendamento EDF (Earliest Deadline First)
    ├── monitor.c        # Thread de monitoramento de burnout e término
    └── utils.c          # Impressão thread-safe (log serializado) e limpeza
