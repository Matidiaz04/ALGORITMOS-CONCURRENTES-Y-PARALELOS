#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

int Compartida = 0; // Variable global compartida entre hilos
pthread_mutex_t lock; // Mutex para sincronización

// Hilo tipo 1: muestra mensaje, duerme y aumenta variable
void* hilo_tipo1(void* arg) {
    int id = *(int*)arg;
    printf("Instancia %d del hilo 1\n", id);
    usleep((rand() % 2001) * 1000); // Pausa aleatoria (0-2 seg)
    pthread_mutex_lock(&lock);
    Compartida++;
    pthread_mutex_unlock(&lock);
    pthread_exit(NULL);
}

// Hilo tipo 2: muestra mensaje, duerme y lee variable
void* hilo_tipo2(void* arg) {
    int id = *(int*)arg;
    printf("Instancia %d del hilo 2\n", id);
    usleep((rand() % 2001) * 1000);
    pthread_mutex_lock(&lock);
    printf("Valor actual de Compartida: %d\n", Compartida);
    pthread_mutex_unlock(&lock);
    pthread_exit(NULL);
}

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

    pthread_t hilos1[N], hilos2[M];
    int ids1[N], ids2[M];

    if (pthread_mutex_init(&lock, NULL) != 0) {
        perror("Error al inicializar el mutex");
        return EXIT_FAILURE;
    }

    srand(time(NULL));

    // Crear hilos tipo 1
    for (int i = 0; i < N; i++) {
        ids1[i] = i;
        if (pthread_create(&hilos1[i], NULL, hilo_tipo1, &ids1[i]) != 0) {
            perror("Error al crear hilo tipo 1");
            return EXIT_FAILURE;
        }
    }

    // Crear hilos tipo 2
    for (int i = 0; i < M; i++) {
        ids2[i] = i;
        if (pthread_create(&hilos2[i], NULL, hilo_tipo2, &ids2[i]) != 0) {
            perror("Error al crear hilo tipo 2");
            return EXIT_FAILURE;
        }
    }

    // Esperar a todos los hilos
    for (int i = 0; i < N; i++)
        pthread_join(hilos1[i], NULL);
    for (int i = 0; i < M; i++)
        pthread_join(hilos2[i], NULL);

    printf("Se ha finalizado la ejecución\n");

    pthread_mutex_destroy(&lock);
    return EXIT_SUCCESS;
}