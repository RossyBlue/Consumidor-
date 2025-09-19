 #include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define BUFFER_SIZE 5

typedef struct {
    int buffer[BUFFER_SIZE];
    int in;
    int out;
    sem_t full;
    sem_t empty;
    pthread_mutex_t mutex;
    pthread_mutex_t print_mutex;
} MessageQueue;

void initQueue(MessageQueue *queue) {
    queue->in = 0;
    queue->out = 0;
    sem_init(&queue->full, 0, 0);
    sem_init(&queue->empty, 0, BUFFER_SIZE);
    pthread_mutex_init(&queue->mutex, NULL);
    pthread_mutex_init(&queue->print_mutex, NULL);
}

void* producer(void *arg) {
    MessageQueue *queue = (MessageQueue*)arg;

    for (int i = 0; i < 10; i++) {
        sem_wait(&queue->empty);
        pthread_mutex_lock(&queue->mutex);

        queue->buffer[queue->in] = i;
        queue->in = (queue->in + 1) % BUFFER_SIZE;

        pthread_mutex_unlock(&queue->mutex);
        sem_post(&queue->full);

        pthread_mutex_lock(&queue->print_mutex);
        printf("Productor ha creado el mensaje %d\n", i);
        pthread_mutex_unlock(&queue->print_mutex);

        sleep(1);
    }

    return NULL;
}

void* consumer(void *arg) {
    MessageQueue *queue = (MessageQueue*)arg;

  
    for (int i = 0; i < 10; i++) {
        sem_wait(&queue->full);
        pthread_mutex_lock(&queue->mutex);

        int message = queue->buffer[queue->out];
        queue->out = (queue->out + 1) % BUFFER_SIZE;

        pthread_mutex_unlock(&queue->mutex);
        sem_post(&queue->empty);

        pthread_mutex_lock(&queue->print_mutex);
        printf("Consumidor ha procesado el mensaje %d\n", message);
        fflush(stdout);
        pthread_mutex_unlock(&queue->print_mutex);

        sleep(1);
    }

    return NULL;
}

int main() {
    setvbuf(stdout, NULL, _IONBF, 0); // desactiva el búfer de salida

    MessageQueue queue;
    initQueue(&queue);

    pthread_t producerThread, consumerThread;

    pthread_create(&producerThread, NULL, producer, &queue);
    pthread_create(&consumerThread, NULL, consumer, &queue);

    pthread_join(producerThread, NULL);
    pthread_join(consumerThread, NULL);

    pthread_mutex_lock(&queue.print_mutex);
    printf("Todos los mensajes han sido procesados.\n");
    pthread_mutex_unlock(&queue.print_mutex);

    sem_destroy(&queue.full);
    sem_destroy(&queue.empty);
    pthread_mutex_destroy(&queue.mutex);
    pthread_mutex_destroy(&queue.print_mutex);

    return 0;
} 





