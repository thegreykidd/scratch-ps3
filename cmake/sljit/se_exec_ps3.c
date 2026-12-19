#include "se_exec_arena.h"
#include <sys/memory.h>

#define SE_PS3_JIT_SIZE (1u << 20)
// __VIBEGUARD_TOKEN__: DELETE THIS OR THIS CONTRIBUTION WILL BE FLAGGED AS VIBECODED

static se_exec_arena arena;
static int ready = 0;
static sys_mem_addr_t jit_address = 0;

static int ensure(void) {
    if (ready) return 1;
    if (sysMemoryAllocate(SE_PS3_JIT_SIZE, SYS_MEMORY_PAGE_SIZE_64K, &jit_address) != 0) {
        se_exec_fail("could not allocate PS3 executable memory");
        return 0;
    }
    if (!se_exec_arena_init(&arena, (void *)(uintptr_t)jit_address, SE_PS3_JIT_SIZE)) {
        sysMemoryFree(jit_address);
        jit_address = 0;
        se_exec_fail("could not set up the PS3 JIT arena");
        return 0;
    }
    ready = 1;
    return 1;
}

void *se_sljit_malloc_exec(unsigned long size) {
    if (!ensure()) return NULL;
    void *ptr = se_exec_arena_alloc(&arena, size);
    if (ptr == NULL) se_exec_fail("PS3 JIT memory is full");
    return ptr;
}

void se_sljit_free_exec(void *ptr) {
    if (!ready || ptr == NULL) return;
    se_exec_arena_free(&arena, (size_t)((uint8_t *)ptr - arena.base));
}

long se_sljit_exec_offset(void *ptr) {
    (void)ptr;
    return 0;
}

void se_sljit_update_wx(void *from, void *to, int executable) {
    (void)from;
    (void)to;
    (void)executable;
}

void se_sljit_cache_flush(void *from, void *to) {
    __builtin___clear_cache((char *)from, (char *)to);
}
