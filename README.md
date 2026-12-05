# 42Cursus

I miei progetti del Common Core di 42 Roma, dalle librerie in C ai programmi Unix e ai progetti grafici con MiniLibX.

## Progetti

| Progetto | Contenuto | Punteggio Intra |
| --- | --- | ---: |
| [Libft](libft/) | Libreria in C per stringhe, memoria e liste concatenate. | 125 |
| [ft_printf](ft_printf/) | Implementazione di `printf` con argomenti variadici e conversioni di base. | 100 |
| [get_next_line](get_nextline/) | Lettura di una riga alla volta da un file descriptor. La versione bonus gestisce più descrittori. | 125 |
| [Born2beroot](born2beroot/) | Firma della macchina virtuale configurata per il progetto di amministrazione Linux. | 125 |
| [so_long](so_long/) | Gioco 2D con mappe `.ber`, oggetti da raccogliere e un’uscita da raggiungere. | 125 |
| [push_swap](push_swap/) | Ordinamento di interi con due stack e un insieme ristretto di operazioni. | 125 |
| [Pipex](pipex/) | Pipeline Unix in C con processi figli, pipe e redirezioni. | 125 |
| [Philosophers](philosophers/philo/) | Simulazione dei filosofi a cena con thread e mutex. | 100 |
| [Minishell](minishell/) | Shell in C con comandi built-in, variabili d’ambiente, pipe e redirezioni. | 125 |
| [NetPractice](netpractice/) | Soluzioni dei dieci esercizi di indirizzamento IPv4 e routing. | 100 |
| [cub3d](cub3d/) | Motore 3D con raycasting, texture e mappe `.cub`. | 115 |

## Compilazione e avvio

Esegui i comandi seguenti dalla radice della repo.

**push_swap** stampa le operazioni necessarie a ordinare gli interi passati come argomenti.

```sh
make -C push_swap
./push_swap/push_swap 3 2 1
```

**Minishell** richiede GNU Readline.

```sh
make -C minishell
./minishell/minishell
```

**cub3d** include MiniLibX. Su macOS servono gli strumenti di sviluppo di Xcode. Su Linux servono le librerie di sviluppo X11, Xext e zlib.

```sh
make -C cub3d
(cd cub3d && ./cub3d maps/valid/normal.cub)
```

## Progetto di gruppo

[ft_transcendence](https://github.com/itrustinshell/transcendence_noDocker)
