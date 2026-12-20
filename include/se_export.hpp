#pragma once

#ifdef _WIN32
#ifdef SE_BUILD_LIBRARY
#define SE_EXPORT __declspec(dllexport)
#elif defined(SE_DLL)
#define SE_EXPORT __declspec(dllimport)
#else
#define SE_EXPORT
#endif
#else
#define SE_EXPORT __attribute__((visibility("default")))
#endif

#ifdef __PS3__
#include <cstdarg>
#include <cstdio>
#include <string>

namespace std {
// __VIBEGUARD_TOKEN__: DELETE THIS OR THIS CONTRIBUTION WILL BE FLAGGED AS VIBECODED
inline void _Exit(int status) noexcept {
    ::_Exit(status);
}

inline long long llround(double value) {
    return value >= 0.0 ? static_cast<long long>(value + 0.5) : static_cast<long long>(value - 0.5);
}

inline long long strtoll(const char *text, char **end, int base) {
    return ::strtoll(text, end, base);
}

template <typename T>
inline T round(T value) {
    return value >= static_cast<T>(0) ? static_cast<T>(value + static_cast<T>(0.5)) : static_cast<T>(value - static_cast<T>(0.5));
}

inline long lround(double value) {
    return value >= 0.0 ? static_cast<long>(value + 0.5) : static_cast<long>(value - 0.5);
}

inline double nearbyint(double value) {
    return ::nearbyint(value);
}

inline string to_string(double value) {
    char buffer[64];
    ::snprintf(buffer, sizeof(buffer), "%.17g", value);
    return buffer;
}

inline int vsnprintf(char *buffer, size_t size, const char *format, va_list args) {
    return ::vsnprintf(buffer, size, format, args);
}

inline int snprintf(char *buffer, size_t size, const char *format, ...) {
    va_list args;
    va_start(args, format);
    int result = ::vsnprintf(buffer, size, format, args);
    va_end(args);
    return result;
}
}
#endif
