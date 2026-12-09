/**
 * Minimal stub daemon for Itemzflow PS5 Fork
 * Provides a valid SELF that can be loaded as a daemon
 * without requiring any PS4 SDK stub libraries
 */

#include <stdio.h>
#include <unistd.h>
#include <pthread.h>

// Simple thread that does nothing (minimal daemon loop)
void* daemon_loop(void* arg) {
    (void)arg;

    // Simple infinite loop - daemon stays alive
    while (1) {
        sleep(60); // Sleep for 60 seconds
    }

    return NULL;
}

int main(int argc, char *argv[]) {
    (void)argc;
    (void)argv;

    // Create a background thread to keep the process alive
    pthread_t thread;
    pthread_create(&thread, NULL, daemon_loop, NULL);

    // Main thread waits (daemon should not exit)
    pthread_join(thread, NULL);

    return 0;
}