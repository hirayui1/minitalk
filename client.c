#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "libft/libft.h"

volatile sig_atomic_t ack = 0;

void	ack_handler(int sig)
{
	(void)sig;
	ack = 1;
}

void	send_char_in_bits(pid_t pid, char c)
{
	int	bit;

	bit = 8;
	while (bit--)
	{
		ack = 0;
		if ((c >> bit) & 1)
		{
			write(1, "1", 1);
			kill(pid, SIGUSR1);
		}
		else
		{
			write(1, "0", 1);
			kill(pid, SIGUSR2);
		}
		while (!ack)
			pause();
	}
}

void	send_string(pid_t pid, char *argv)
{
	int	i;

	i = 0;
	while (argv[i])
	{
		write(1, "for ", 4);
		write(1, &argv[i], 1);
		write(1, ": ", 2);
		send_char_in_bits(pid, argv[i]);
		write(1, "\n", 1);
		i++;
	}
}

int	main(int argc, char **argv)
{
	if (argc < 2)
		return (0);
	struct sigaction psa;
	psa.sa_handler = ack_handler;
	sigaction(SIGUSR1, &psa, NULL);
	send_string(ft_atoi(argv[1]), argv[2]); // change to ft_atoi later
	return (0);
}
