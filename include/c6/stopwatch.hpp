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

#if 0 // XP2 scaffold
// GameCore::Stopwatch
namespace GameCore {
class Stopwatch {
private:
    enum  { DEFAULT_ID = 0, };
    using TimerValueType = double;
public:
    // XP2 declaration 0x2d52180
    Stopwatch(double dtsecondsThreshold, const char * szMessage, const uint nID, const Types::IOPath * szLogFile, uint logFlags, bool bDisable, bool bShowNesting);
    // XP2 declaration 0x2d521d0
    Stopwatch(GameCore::Interfaces::ILogFile1 * pkLogFile, const char * szMessage, const uint nID, bool bDisable, bool bShowNesting);
    // XP2 declaration 0x2d52230
    Stopwatch(double dtsecondsThreshold, GameCore::Interfaces::ILogFile1 * pkLogFile, const char * szMessage, const uint nID, bool bDisable, bool bShowNesting);
    // XP2 declaration 0x2a0d780
    void SetDisabled(bool bState);
    // No separate body
    void SetEnabled(bool);
    // No separate body
    void SetThreshold(double);
    // No separate body
    uint GetID() const;
    // No separate body
    void SetID(uint);
    // No separate body
    int GetData0() const;
    // No separate body
    int GetData1() const;
    // No separate body
    void SetData1(int);
    // No separate body
    void SendEventOnCompletion(bool);
    // XP2 declaration 0x2d52600
    static GameCore::Stopwatch::TimerValueType PeekTimer();
    // XP2 declaration 0x2d52610
    static GameCore::Stopwatch::TimerValueType GetTimerDelta(double dFrom);
    // XP2 declaration 0x2d525d0
    static void SetLoggingDepth(int iDepth);
protected:
    // XP2 declaration 0x2d522f0
    void Log(const char * szMessage, double dtSeconds);
private:
    const char * m_szMessage;  // offset 0x0
    uint m_nID;  // offset 0x8
    const Types::IOPath * m_szLogFile;  // offset 0x10
    GameCore::Interfaces::ILogFile1 * m_pkLogFile;  // offset 0x18
    double m_dtseconds;  // offset 0x20
    double m_dtsecondsThreshold;  // offset 0x28
    uint m_logFlags;  // offset 0x30
    int m_nesting;  // offset 0x34
    int m_iData0;  // offset 0x38
    int m_iData1;  // offset 0x3c
    bool m_bStarted;  // offset 0x40
    bool m_bDisable;  // offset 0x41
    bool m_bShowNesting;  // offset 0x42
    bool m_bSendEvent;  // offset 0x43
    double m_dStartTime;  // offset 0x48
    static bool ms_bGlobalDisable;
    static int ms_iLoggingDepth;
};
}
#endif // XP2 scaffold
