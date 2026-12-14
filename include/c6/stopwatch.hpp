#pragma once

#include <cstdint>
#include <functional>

namespace c6 {
struct Stopwatch {
    struct Timer {
        std::function<double()> peek;
        std::function<void(const Stopwatch&, const char*, double)> log;
    };
    Stopwatch(Timer&, const char*, std::uint32_t, const wchar_t*, std::uint32_t, bool, bool);
    Stopwatch(const Stopwatch&) = delete;
    Stopwatch& operator=(const Stopwatch&) = delete;
    ~Stopwatch();
    void Start();
    void End();
    void SetMessage(const char*);
    void SetData0(std::int32_t);
    double GetDeltaInSeconds() const;
    static void SetGlobalDisabled(bool);
    static void SetGlobalEnabled(bool);
    static bool GetGlobalDisabled();
    static bool GetGlobalEnabled();

    Timer& timer;
    const char* message;
    std::uint32_t id;
    const wchar_t* path;
    double seconds = 0, threshold = -1;
    std::uint32_t flags;
    std::int32_t nesting, data0 = 0, data1 = 0;
    bool started = false, disabled, show_nesting, send_event;
    double start_time = 0;
private:
    static inline bool global_disabled = false;
    static inline std::int32_t depth = 0;
};
} // namespace c6
