#include <unistd.h>
#include <stddef.h>
#include <stdio.h>
#include <signal.h>
void    ft_write(char c)
{
        write(1, &c, 1);
}
int     pwr(int pwr)
{
        int     n;
        n = 1;
        while (pwr--)
                n *= 2;
        return (n);
}
void    write_and_reset(int *arr)
{
        int     bit;
        int     decimal;

	decimal = 0;
        bit = 0;
        while (bit < 8)
        {
                if (arr[bit] == 1)
                        decimal += pwr(7 - bit);
                bit++;
        }
        ft_write(decimal);
        bit = 0;
        while (bit < 8)
                arr[bit++] = 0;
}
void    signal_handler(int sig, siginfo_t *info, void *context)
{
        static int arr[8];
        static int      i = 0;
        (void)context;
        if (sig == SIGUSR1)
                arr[i++] = 1;
        else if (sig == SIGUSR2)
                arr[i++] = 0;
        if (i == 8)
        {
                write_and_reset(arr);
                i = 0;
        }
        kill(info->si_pid, SIGUSR1);
}
void    manager(void)
{
        struct sigaction psa;
        psa.sa_flags = SA_SIGINFO;
        psa.sa_sigaction = signal_handler;
        sigemptyset(&psa.sa_mask);
        sigaction(SIGUSR1, &psa, NULL);
        sigaction(SIGUSR2, &psa, NULL);
}
int     main(void)
{
        pid_t   pid;
        pid = getpid();
        printf("%d\n", pid);
        manager();
        while (1)
        {
        }
        return (0);
}
