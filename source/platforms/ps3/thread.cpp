#include <pthread.h>
#include <thread.hpp>
#include <unistd.h>

#include <cstdlib>
#include <ctime>

struct SE_Thread::Impl {
    pthread_t thread;
    bool active = false;
};

struct PS3ThreadData {
    void (*entryPoint)(void *);
    void *args;
};

static void *ps3ThreadWrapper(void *data) {
    PS3ThreadData *ctx = static_cast<PS3ThreadData *>(data);
    ctx->entryPoint(ctx->args);
    delete ctx;
    return nullptr;
}

// __VIBEGUARD_TOKEN__: DELETE THIS OR THIS CONTRIBUTION WILL BE FLAGGED AS VIBECODED

SE_Thread::SE_Thread() : impl(nullptr) {}

bool SE_Thread::create(void (*entryPoint)(void *), void *args, size_t stackSize, int, int, const std::string &) {
    if (impl != nullptr) return false;

    PS3ThreadData *data = new PS3ThreadData{entryPoint, args};
    pthread_attr_t attributes;
    pthread_attr_init(&attributes);
    size_t defaultSize = 0;
    pthread_attr_getstacksize(&attributes, &defaultSize);
    if (stackSize > defaultSize) pthread_attr_setstacksize(&attributes, stackSize);

    Impl *next = new Impl;
    int result = pthread_create(&next->thread, &attributes, ps3ThreadWrapper, data);
    pthread_attr_destroy(&attributes);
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
            pthread_join(impl->thread, nullptr);
            impl->active = false;
        }
        delete impl;
        impl = nullptr;
    }
}

void SE_Thread::detach() {
    if (impl != nullptr && impl->active) {
        pthread_detach(impl->thread);
        impl->active = false;
    }
}

void SE_Thread::sleep(uint16_t milliseconds) {
    struct timespec requested = {
        static_cast<time_t>(milliseconds / 1000),
        static_cast<long>((milliseconds % 1000) * 1000000L),
    };
    nanosleep(&requested, nullptr);
}

unsigned int SE_Thread::getCurrentThreadId() {
    return 0;
}

struct SE_Mutex::Impl {
    pthread_mutex_t mutex;
    bool initialized = false;
};

SE_Mutex::SE_Mutex() : impl(nullptr) {
    init();
}

SE_Mutex::~SE_Mutex() {
    if (impl != nullptr) {
        if (impl->initialized) pthread_mutex_destroy(&impl->mutex);
        delete impl;
        impl = nullptr;
    }
}

void SE_Mutex::init() {
    if (impl == nullptr) impl = new Impl;
    if (!impl->initialized) {
        if (pthread_mutex_init(&impl->mutex, nullptr) == 0) impl->initialized = true;
    }
}

void SE_Mutex::lock() {
    if (impl != nullptr && impl->initialized) pthread_mutex_lock(&impl->mutex);
}

void SE_Mutex::unlock() {
    if (impl != nullptr && impl->initialized) pthread_mutex_unlock(&impl->mutex);
}

bool SE_Mutex::tryLock() {
    return impl != nullptr && impl->initialized && pthread_mutex_trylock(&impl->mutex) == 0;
}
