#include <stdio.h>
#include <stdlib.h>

#if defined(__GNUC__) || defined(__clang__)
    #include <pthread.h>
#endif

#define ERROR_CHECK(cond)                                              \
    do                                                                 \
    {                                                                  \
        if (!(cond))                                                   \
        {                                                              \
            fprintf(stderr, "\nError at %s:%d: ", __FILE__, __LINE__); \
            fprintf(stderr, "\nFailed Condition: %s\n", #cond);        \
            exit(EXIT_FAILURE);                                        \
        }                                                              \
    } while (0)

long thread_count;

void *hello(void *rank);

int main(int argc, char *argv[])
{
    pthread_t *thread_handles = NULL;

    if (argc != 2)
    {
        fprintf(stderr, "Usage: %s <number_of_threads>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char *end = NULL;
    thread_count = strtol(argv[1], &end, 10);

    ERROR_CHECK(*end == '\0' || thread_count > 0);

    thread_handles = (pthread_t *)malloc(sizeof(pthread_t) * thread_count);

    ERROR_CHECK(thread_handles != NULL);

    for (long thread = 0; thread < thread_count; thread++)
    {
        ERROR_CHECK(
            pthread_create(
                &thread_handles[thread], 
                NULL, 
                hello, 
                (void *)thread
            ) == 0
        );
    }

    fprintf(stdout, "Hello from main thread!\n");

    for (long thread = 0; thread < thread_count; thread++)
    {
        ERROR_CHECK(
            pthread_join(
                thread_handles[thread],
                NULL
            ) == 0
        );
    }

    free(thread_handles);

    return EXIT_SUCCESS;
}

void *hello(void *rank)
{
    long my_rank = (long)rank;

    fprintf(stdout, "Hello from thread %ld of %ld!\n", my_rank, thread_count);

    return NULL;
}