#pragma once

#include "XP2/Types.hpp"

#include <cstdint>
#include <functional>

namespace GameCore {

struct Stopwatch {
    using TimerValueType = double;

    struct Timer {
        std::function<double()> peek;
        std::function<void(const Stopwatch&, const char*, double)> log;
    };
    Stopwatch(Timer&, const char*, std::uint32_t, const wchar_t*, std::uint32_t, bool, bool);
    Stopwatch(double dtsecondsThreshold, const char* szMessage, unsigned int nID,
              const wchar_t* szLogFile, unsigned int logFlags, bool bDisable, bool bShowNesting);
    Stopwatch(GameCore::Interfaces::ILogFile1* pkLogFile, const char* szMessage, unsigned int nID,
              bool bDisable, bool bShowNesting);
    Stopwatch(double dtsecondsThreshold, GameCore::Interfaces::ILogFile1* pkLogFile,
              const char* szMessage, unsigned int nID, bool bDisable, bool bShowNesting);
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
    GameCore::Interfaces::ILogFile1* log_file = nullptr;
    double seconds = 0, threshold = -1;
    std::uint32_t flags;
    std::int32_t nesting, data0 = 0, data1 = 0;
    bool started = false, disabled, show_nesting, send_event;
    double start_time = 0;
private:
    Stopwatch(Timer&, double, GameCore::Interfaces::ILogFile1*, const char*, std::uint32_t,
              const wchar_t*, std::uint32_t, bool, bool);
    static Timer& DefaultTimer();
    static inline bool global_disabled = false;
    static inline std::int32_t depth = 0;

public:
    // XP2 declaration 0x2a0d780
    void SetDisabled(bool bState);
    // XP2 declaration 0x2d522f0
    void Log(const char * szMessage, double dtSeconds);
    // XP2 declaration 0x2d525d0
    static void SetLoggingDepth(int iDepth);
    static TimerValueType PeekTimer();
    static TimerValueType GetTimerDelta(double dFrom);
};

} // namespace GameCore
