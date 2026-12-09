/*
 * Minimal pthread stubs for OpenOrbis toolchain
 * Provides implementations for pthread functions required by libc++
 * when linking with -nostdlib
 */

#include <pthread.h>
#include <stdint.h>
#include <signal.h>

extern "C" {

// Thread management
pthread_t pthread_self(void) {
    return (pthread_t)1;
}

int pthread_equal(pthread_t t1, pthread_t t2) {
    (void)t1;
    (void)t2;
    return 0;
}

int pthread_create(pthread_t* thread, const pthread_attr_t* attr, void* (*start_routine)(void*), void* arg) {
    (void)thread;
    (void)attr;
    (void)start_routine;
    (void)arg;
    return 0;
}

int pthread_join(pthread_t thread, void** retval) {
    (void)thread;
    (void)retval;
    return 0;
}

int pthread_detach(pthread_t thread) {
    (void)thread;
    return 0;
}

void pthread_exit(void* retval) {
    (void)retval;
    while (1) {}
}

// Mutex functions
int pthread_mutex_init(pthread_mutex_t* mutex, const pthread_mutexattr_t* attr) {
    (void)mutex;
    (void)attr;
    return 0;
}

int pthread_mutex_destroy(pthread_mutex_t* mutex) {
    (void)mutex;
    return 0;
}

int pthread_mutex_lock(pthread_mutex_t* mutex) {
    (void)mutex;
    return 0;
}

int pthread_mutex_unlock(pthread_mutex_t* mutex) {
    (void)mutex;
    return 0;
}

int pthread_mutex_trylock(pthread_mutex_t* mutex) {
    (void)mutex;
    return 0;
}

// Mutex attributes
int pthread_mutexattr_init(pthread_mutexattr_t* attr) {
    (void)attr;
    return 0;
}

int pthread_mutexattr_destroy(pthread_mutexattr_t* attr) {
    (void)attr;
    return 0;
}

int pthread_mutexattr_settype(pthread_mutexattr_t* attr, int type) {
    (void)attr;
    (void)type;
    return 0;
}

// Condition variables
int pthread_cond_init(pthread_cond_t* cond, const pthread_condattr_t* attr) {
    (void)cond;
    (void)attr;
    return 0;
}

int pthread_cond_destroy(pthread_cond_t* cond) {
    (void)cond;
    return 0;
}

int pthread_cond_wait(pthread_cond_t* cond, pthread_mutex_t* mutex) {
    (void)cond;
    (void)mutex;
    return 0;
}

int pthread_cond_timedwait(pthread_cond_t* cond, pthread_mutex_t* mutex, const struct timespec* abstime) {
    (void)cond;
    (void)mutex;
    (void)abstime;
    return 0;
}

int pthread_cond_signal(pthread_cond_t* cond) {
    (void)cond;
    return 0;
}

int pthread_cond_broadcast(pthread_cond_t* cond) {
    (void)cond;
    return 0;
}

// Thread-specific data
int pthread_key_create(pthread_key_t* key, void (*destructor)(void*)) {
    (void)key;
    (void)destructor;
    return 0;
}

int pthread_key_delete(pthread_key_t key) {
    (void)key;
    return 0;
}

void* pthread_getspecific(pthread_key_t key) {
    (void)key;
    return NULL;
}

int pthread_setspecific(pthread_key_t key, const void* value) {
    (void)key;
    (void)value;
    return 0;
}

// Thread attributes
int pthread_attr_init(pthread_attr_t* attr) {
    (void)attr;
    return 0;
}

int pthread_attr_destroy(pthread_attr_t* attr) {
    (void)attr;
    return 0;
}

int pthread_attr_setdetachstate(pthread_attr_t* attr, int detachstate) {
    (void)attr;
    (void)detachstate;
    return 0;
}

int pthread_attr_getdetachstate(const pthread_attr_t* attr, int* detachstate) {
    (void)attr;
    (void)detachstate;
    return 0;
}

// Once control
int pthread_once(pthread_once_t* once_control, void (*init_routine)(void)) {
    (void)once_control;
    (void)init_routine;
    return 0;
}

// RWLock
int pthread_rwlock_init(pthread_rwlock_t* rwlock, const pthread_rwlockattr_t* attr) {
    (void)rwlock;
    (void)attr;
    return 0;
}

int pthread_rwlock_destroy(pthread_rwlock_t* rwlock) {
    (void)rwlock;
    return 0;
}

int pthread_rwlock_rdlock(pthread_rwlock_t* rwlock) {
    (void)rwlock;
    return 0;
}

int pthread_rwlock_wrlock(pthread_rwlock_t* rwlock) {
    (void)rwlock;
    return 0;
}

int pthread_rwlock_unlock(pthread_rwlock_t* rwlock) {
    (void)rwlock;
    return 0;
}

// Signal mask
int pthread_sigmask(int how, const sigset_t* set, sigset_t* oldset) {
    (void)how;
    (void)set;
    (void)oldset;
    return 0;
}

} // extern "C"