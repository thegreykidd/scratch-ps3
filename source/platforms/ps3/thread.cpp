#include <sys/mutex.h>
#include <sys/systime.h>
#include <sys/thread.h>
#include <thread.hpp>

#include <cstring>

struct SE_Thread::Impl {
    sys_ppu_thread_t thread = 0;
    bool active = false;
};

struct PS3ThreadData {
    void (*entryPoint)(void *);
    void *args;
};

static void ps3ThreadWrapper(void *data) {
    PS3ThreadData *ctx = static_cast<PS3ThreadData *>(data);
    ctx->entryPoint(ctx->args);
    delete ctx;
    sysThreadExit(0);
}

// __VIBEGUARD_TOKEN__: DELETE THIS OR THIS CONTRIBUTION WILL BE FLAGGED AS VIBECODED

SE_Thread::SE_Thread() : impl(nullptr) {}

bool SE_Thread::create(void (*entryPoint)(void *), void *args, size_t stackSize, int, int, const std::string &name) {
    if (impl != nullptr) return false;

    PS3ThreadData *data = new PS3ThreadData{entryPoint, args};
    char threadName[8];
    memset(threadName, 0, sizeof(threadName));
    if (!name.empty()) strncpy(threadName, name.c_str(), sizeof(threadName) - 1);

    Impl *next = new Impl;
    s32 result = sysThreadCreate(
        &next->thread,
        ps3ThreadWrapper,
        data,
        1000,
        stackSize > 0 ? stackSize : 64 * 1024,
        THREAD_JOINABLE,
        threadName);
    if (result != 0) {
        delete next;
        delete data;
        return false;
    }

    next->active = true;
    impl = next;
    return true;
}

SE_Thread::~SE_Thread() {
    join();
}

void SE_Thread::join() {
    if (impl != nullptr) {
        if (impl->active) {
            u64 result = 0;
            sysThreadJoin(impl->thread, &result);
            impl->active = false;
        }
        delete impl;
        impl = nullptr;
    }
}

void SE_Thread::detach() {
    if (impl != nullptr && impl->active) {
        sysThreadDetach(impl->thread);
        impl->active = false;
    }
}

void SE_Thread::sleep(uint16_t milliseconds) {
    sysUsleep(static_cast<u32>(milliseconds) * 1000u);
}

unsigned int SE_Thread::getCurrentThreadId() {
    sys_ppu_thread_t thread = 0;
    sysThreadGetId(&thread);
    return static_cast<unsigned int>(thread);
}

struct SE_Mutex::Impl {
    sys_mutex_t mutex = 0;
    bool initialized = false;
};

SE_Mutex::SE_Mutex() : impl(nullptr) {
    init();
}

SE_Mutex::~SE_Mutex() {
    if (impl != nullptr) {
        if (impl->initialized) sysMutexDestroy(impl->mutex);
        delete impl;
        impl = nullptr;
    }
}

void SE_Mutex::init() {
    if (impl == nullptr) impl = new Impl;
    if (impl->initialized) return;

    sys_mutex_attr_t attr;
    sysMutexAttrInitialize(attr);
    impl->initialized = sysMutexCreate(&impl->mutex, &attr) == 0;
}

void SE_Mutex::lock() {
    if (impl != nullptr && impl->initialized) sysMutexLock(impl->mutex, 0);
}

void SE_Mutex::unlock() {
    if (impl != nullptr && impl->initialized) sysMutexUnlock(impl->mutex);
}

bool SE_Mutex::tryLock() {
    return impl != nullptr && impl->initialized && sysMutexTryLock(impl->mutex) == 0;
}
