#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>

#if defined(__GNUC__) || defined(__clang__)
    #include <pthread.h>
#endif

#define PTHREAD_ERROR_CHECK(call)                           \
    do                                                      \
    {                                                       \
        int __err = (call);                                 \
        if (__err != 0)                                     \
        {                                                   \
            errno = __err;                                  \
            fprintf(stderr, "PTHREAD ERROR at %s:%d: %s\n", \
                    __FILE__, __LINE__, strerror(errno));   \
            exit(EXIT_FAILURE);                             \
        }                                                   \
    } while (0)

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

void *hello(void *arg);

int main(int argc, char *argv[])
{
    pthread_t *thread_handles = NULL;
    long *thread_ids = NULL;

    if (argc != 2)
    {
        fprintf(stderr, "Usage: %s <number_of_threads>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char *end = NULL;
    thread_count = strtol(argv[1], &end, 10);

    ERROR_CHECK(*end == '\0' && thread_count > 0);

    thread_handles = malloc(sizeof(pthread_t) * thread_count);
    ERROR_CHECK(thread_handles != NULL);

    thread_ids = malloc(sizeof(long) * thread_count);
    ERROR_CHECK(thread_ids != NULL);

    for (long thread = 0; thread < thread_count; thread++)
    {
        thread_ids[thread] = thread;
        PTHREAD_ERROR_CHECK(
            pthread_create(
                &thread_handles[thread],
                NULL,
                hello,
                &thread_ids[thread]
            )
        );
    }

    printf("Hello from main thread!\n");

    for (long thread = 0; thread < thread_count; thread++)
    {
        PTHREAD_ERROR_CHECK(
            pthread_join(
                thread_handles[thread], 
                NULL
            )
        );
    }

    free(thread_ids);
    free(thread_handles);

    return EXIT_SUCCESS;
}

void *hello(void *arg)
{
    long my_rank = *(long *)arg;
    printf("Hello from thread %ld of %ld!\n", my_rank, thread_count);
    return NULL;
}