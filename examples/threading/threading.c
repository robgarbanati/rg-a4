#include "threading.h"
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>

// Optional: use these functions to add debug or error prints to your application
#define DEBUG_LOG(msg,...)
//#define DEBUG_LOG(msg,...) printf("threading: " msg "\n" , ##__VA_ARGS__)
#define ERROR_LOG(msg,...) printf("threading ERROR: " msg "\n" , ##__VA_ARGS__)

void* threadfunc(void* thread_param)
{
    struct thread_data *td = (struct thread_data *)thread_param;
    int rc;

    td->thread_complete_success = false;

    usleep(td->wait_to_obtain_ms * 1000);

    rc = pthread_mutex_lock(td->mutex);
    if (rc != 0) {
        ERROR_LOG("pthread_mutex_lock: %s", strerror(rc));
        return thread_param;
    }

    usleep(td->wait_to_release_ms * 1000);

    rc = pthread_mutex_unlock(td->mutex);
    if (rc != 0) {
        ERROR_LOG("pthread_mutex_unlock: %s", strerror(rc));
        return thread_param;
    }

    td->thread_complete_success = true;
    return thread_param;
}


bool start_thread_obtaining_mutex(pthread_t *thread, pthread_mutex_t *mutex, int wait_to_obtain_ms, int wait_to_release_ms)
{
    /**
     * TODO: allocate memory for thread_data, setup mutex and wait arguments, pass thread_data to created thread
     * using threadfunc() as entry point.
     *
     * return true if successful.
     *
     * See implementation details in threading.h file comment block
     */
    struct thread_data *td = malloc(sizeof(struct thread_data));
    if (td == NULL) {
        ERROR_LOG("malloc: %s", strerror(errno));
        return false;
    }

    td->mutex = mutex;
    td->wait_to_obtain_ms = wait_to_obtain_ms;
    td->wait_to_release_ms = wait_to_release_ms;
    td->thread_complete_success = false;

    int rc = pthread_create(thread, NULL, threadfunc, td);
    if (rc != 0) {
        ERROR_LOG("pthread_create: %s", strerror(rc));
        free(td);
        return false;
    }

    return true;
}

