// What macOS does otherwise than Linux and Windows (included via runtime/platform.h on macOS only).
// Threads: macOS starts one with 512 KB of stack where Linux gives it 8 MB and Windows the program's 256 MB (Makefile,
// --stack), and a Vulkan driver compiles shaders on the thread that asks for a pipeline: Mesa's NVK recurses along the
// shader's control flow there. So a thread started without attributes gets PLAT_THREAD_STACK. Address space only: the
// pages are backed as they are touched.
#pragma once
#include <pthread.h>
#include <stddef.h>

#define PLAT_THREAD_STACK ((size_t)16 << 20)

static inline int plat_pthread_create(pthread_t *t, const pthread_attr_t *attr, void *(*fn)(void *), void *arg) {
    if (attr) return pthread_create(t, attr, fn, arg);
    pthread_attr_t a;
    int rc = pthread_attr_init(&a);
    if (rc) return rc;
    rc = pthread_attr_setstacksize(&a, PLAT_THREAD_STACK);
    if (!rc) rc = pthread_create(t, &a, fn, arg);
    pthread_attr_destroy(&a);
    return rc;
}
#define pthread_create(t, attr, fn, arg) plat_pthread_create(t, attr, fn, arg)
