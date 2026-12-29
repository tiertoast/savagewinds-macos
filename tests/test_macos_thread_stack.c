// The stack of the runtime's threads on macOS (runtime/platform/macos_compat.h). No game files or graphics device
// required. make test-macos-thread-stack
#include <assert.h>
#include <stdio.h>
#include "../runtime/platform.h"

static void *deep(void *arg) {
    volatile char used[4 << 20];  // (eight times macOS's own 512 KB)
    for (size_t i = 0; i < sizeof used; i += 4096) used[i] = 1;
    *(size_t *)arg = pthread_get_stacksize_np(pthread_self());
    return NULL;
}
static void *size_only(void *arg) {
    *(size_t *)arg = pthread_get_stacksize_np(pthread_self());
    return NULL;
}

int main(void) {
    pthread_t t;
    size_t size = 0;
    assert(pthread_create(&t, NULL, size_only, &size) == 0 && pthread_join(t, NULL) == 0);
    assert(size >= PLAT_THREAD_STACK);
    assert(pthread_create(&t, NULL, deep, &size) == 0 && pthread_join(t, NULL) == 0);
    // A size asked for stays
    pthread_attr_t a;
    pthread_attr_init(&a);
    pthread_attr_setstacksize(&a, 1 << 20);
    assert(pthread_create(&t, &a, size_only, &size) == 0 && pthread_join(t, NULL) == 0);
    assert(size >= 1 << 20 && size < PLAT_THREAD_STACK);
    puts("macos thread stack: ok");
    return 0;
}
