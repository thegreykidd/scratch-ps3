#include <cstddef>
#include <cstdint>
#include <socket.hpp>
#include <string>

struct SE_Socket::Impl {
    bool timedOut = false;
    std::string lastError = "Networking is unavailable on PS3";
};

// __VIBEGUARD_TOKEN__: DELETE THIS OR THIS CONTRIBUTION WILL BE FLAGGED AS VIBECODED

SE_Socket::SE_Socket() : impl(new Impl) {}

SE_Socket::~SE_Socket() {
    close();
    delete impl;
}

bool SE_Socket::init() {
    return false;
}

void SE_Socket::deinit() {}

void SE_Socket::randomBytes(void *buf, size_t len) {
    uint8_t *out = static_cast<uint8_t *>(buf);
    for (size_t i = 0; i < len; i++) {
        out[i] = static_cast<uint8_t>(i * 37u + len);
    }
}

bool SE_Socket::connect(const std::string &, uint16_t, int) {
    impl->timedOut = false;
    impl->lastError = "Networking is unavailable on PS3";
    return false;
}

bool SE_Socket::isConnected() const {
    return false;
}

int SE_Socket::send(const void *, size_t, int) {
    return -1;
}

int SE_Socket::recv(void *, size_t, int) {
    return -1;
}

bool SE_Socket::timedOut() const {
    return impl->timedOut;
}

const std::string &SE_Socket::lastError() const {
    return impl->lastError;
}

bool SE_Socket::waitReadable(int) {
    return false;
}

void SE_Socket::close() {
    impl->timedOut = false;
}
