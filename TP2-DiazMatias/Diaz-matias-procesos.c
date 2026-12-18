#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <time.h>

int main(int argc, char* argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Error: Uso correcto: %s N M\n", argv[0]);
        return EXIT_FAILURE;
    }

    int N = atoi(argv[1]);
    int M = atoi(argv[2]);

    if (N <= 0 || M <= 0) {
        fprintf(stderr, "Error: N y M deben ser mayores que 0\n");
        return EXIT_FAILURE;
    }

    int Compartida = 0; // Cada proceso tiene su copia
    srand(time(NULL));

    // Crear N procesos tipo 1
    for (int i = 0; i < N; i++) {
        pid_t pid = fork();
        if (pid < 0) {
            perror("Error al crear proceso tipo 1");
            return EXIT_FAILURE;
        }
        if (pid == 0) {
            printf("Instancia %d del proceso tipo 1\n", i);
            usleep((rand() % 2001) * 1000);
            Compartida++;
            exit(0);
        }
    }

    // Crear M procesos tipo 2
    for (int i = 0; i < M; i++) {
        pid_t pid = fork();
        if (pid < 0) {
            perror("Error al crear proceso tipo 2");
            return EXIT_FAILURE;
        }
        if (pid == 0) {
            printf("Instancia %d del proceso tipo 2\n", i);
            usleep((rand() % 2001) * 1000);
            printf("Valor actual de Compartida: %d\n", Compartida);
            exit(0);
        }
    }

    // Esperar todos los hijos
    for (int i = 0; i < N + M; i++)
        wait(NULL);

    printf("Se ha finalizado la ejecución\n");
    return EXIT_SUCCESS;
}