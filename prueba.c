
#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main() {
    pid_t pid1, pid2;

    printf("Padre: PID=%d\n", getpid());

    pid1 = fork();
    if (pid1 == 0) {
        // Primer hijo: será zombi temporalmente
        printf("Hijo 1: PID=%d, PPID=%d\n", getpid(), getppid());
        return 0; // Termina sin que el padre haga wait aún
    }

    pid2 = fork();
    if (pid2 == 0) {
        // Segundo hijo: ejecuta un programa con exec
        printf("Hijo 2 (antes de exec): PID=%d, PPID=%d\n", getpid(), getppid());
        execl("/bin/ls", "ls", "-l", NULL);
        perror("execl"); // Solo si falla
        return 1;
    }

    // Padre
    sleep(5); // Permitir que el hijo 1 sea zombi temporalmente

    // Comandos para observar desde otra terminal:
    // ps -l
    // ps aux --forest
    // pstree -p

    // Esperamos a ambos hijos (el zombi desaparecerá)
    wait(NULL);
    wait(NULL);

    printf("Padre termina.\n");
    return 0;
}