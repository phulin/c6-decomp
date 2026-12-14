#pragma once

#include "XP2/Types.hpp"

#include <cstdint>
#include <functional>

namespace GameCore {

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

public:
    // XP2 declaration 0x2a0d780
    void SetDisabled(bool bState);
    // XP2 declaration 0x2d52180
    static void Construct(double dtsecondsThreshold, const char * szMessage, const unsigned int nID, const ::Types::IOPath * szLogFile, unsigned int logFlags, bool bDisable, bool bShowNesting);
    // XP2 declaration 0x2d521d0
    static void Construct(GameCore::Interfaces::ILogFile1 * pkLogFile, const char * szMessage, const unsigned int nID, bool bDisable, bool bShowNesting);
    // XP2 declaration 0x2d52230
    static void Construct(double dtsecondsThreshold, GameCore::Interfaces::ILogFile1 * pkLogFile, const char * szMessage, const unsigned int nID, bool bDisable, bool bShowNesting);
    // XP2 declaration 0x2d522f0
    void Log(const char * szMessage, double dtSeconds);
    // XP2 declaration 0x2d525d0
    static void SetLoggingDepth(int iDepth);
    // XP2 declaration 0x2d52600
    // DWARF: static GameCore::Stopwatch::TimerValueType PeekTimer();
    static ::xp2::Type<"GameCore::Stopwatch::TimerValueType"> PeekTimer();
    // XP2 declaration 0x2d52610
    // DWARF: static GameCore::Stopwatch::TimerValueType GetTimerDelta(double dFrom);
    static ::xp2::Type<"GameCore::Stopwatch::TimerValueType"> GetTimerDelta(double dFrom);
};

} // namespace GameCore
