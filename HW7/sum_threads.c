#define _POSIX_C_SOURCE 200809L

#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define THREAD_COUNT 4

struct ThreadData {
    int *array;
    size_t start;
    size_t end;
};

static long long sum = 0;
static pthread_mutex_t sum_mutex = PTHREAD_MUTEX_INITIALIZER;

static void *sum_part(void *arg)
{
    struct ThreadData *data = arg;
    long long local_sum = 0;

    for (size_t i = data->start; i < data->end; ++i) {
        local_sum += data->array[i];
    }

    pthread_mutex_lock(&sum_mutex);
    sum += local_sum;
    pthread_mutex_unlock(&sum_mutex);

    return NULL;
}

int main(void)
{
    int n;
    int *array;
    pthread_t threads[THREAD_COUNT];
    struct ThreadData data[THREAD_COUNT];

    if (scanf("%d", &n) != 1 || n <= 0) {
        return 1;
    }

    array = malloc((size_t)n * sizeof(*array));
    if (array == NULL) {
        return 1;
    }

    srand((unsigned int)time(NULL));

    for (int i = 0; i < n; ++i) {
        array[i] = rand() % 100;
    }

    for (int i = 0; i < n; ++i) {
        if (i > 0) {
            printf(" ");
        }
        printf("%d", array[i]);
    }
    printf("\n");

    for (int i = 0; i < THREAD_COUNT; ++i) {
        size_t start = (size_t)n * (size_t)i / THREAD_COUNT;
        size_t end = (size_t)n * (size_t)(i + 1) / THREAD_COUNT;

        data[i].array = array;
        data[i].start = start;
        data[i].end = end;

        if (pthread_create(&threads[i], NULL, sum_part, &data[i]) != 0) {
            free(array);
            return 1;
        }
    }

    for (int i = 0; i < THREAD_COUNT; ++i) {
        if (pthread_join(threads[i], NULL) != 0) {
            free(array);
            return 1;
        }
    }

    printf("%lld\n", sum);

    free(array);
    pthread_mutex_destroy(&sum_mutex);
    return 0;
}
