#include <chrono>
#include <timer.hpp>

static uint64_t nowNs(bool realTime) {
    if (!realTime && Timer::virtualClockActive()) return static_cast<uint64_t>(Timer::virtualClockNs());
    const auto duration = std::chrono::steady_clock::now().time_since_epoch();
    return static_cast<uint64_t>(std::chrono::duration_cast<std::chrono::nanoseconds>(duration).count());
}

Timer::Timer(const bool autoStart, const bool realTime) : realTime(realTime) {
    if (autoStart) start();
}

void Timer::start() {
    startTime = nowNs(realTime);
}

uint64_t Timer::getTimeMs() {
    return (nowNs(realTime) - startTime) / 1000000;
}

double Timer::getTimeMsDouble() {
    return static_cast<double>(nowNs(realTime) - startTime) / 1000000.0;
}
