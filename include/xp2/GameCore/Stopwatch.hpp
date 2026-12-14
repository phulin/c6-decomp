#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore {

class Stopwatch {
public:
    // XP2 declaration 0x2a0d780
    void SetDisabled(bool bState);
    // XP2 declaration 0x2d52180
    Stopwatch(double dtsecondsThreshold, const char * szMessage, const unsigned int nID, const Types::IOPath * szLogFile, unsigned int logFlags, bool bDisable, bool bShowNesting);
    // XP2 declaration 0x2d521d0
    Stopwatch(GameCore::Interfaces::ILogFile1 * pkLogFile, const char * szMessage, const unsigned int nID, bool bDisable, bool bShowNesting);
    // XP2 declaration 0x2d52230
    Stopwatch(double dtsecondsThreshold, GameCore::Interfaces::ILogFile1 * pkLogFile, const char * szMessage, const unsigned int nID, bool bDisable, bool bShowNesting);
protected:
    // XP2 declaration 0x2d522f0
    void Log(const char * szMessage, double dtSeconds);
public:
    // XP2 declaration 0x2d525d0
    static void SetLoggingDepth(int iDepth);
    // XP2 declaration 0x2d52600
    // DWARF: static GameCore::Stopwatch::TimerValueType PeekTimer();
    static xp2::Type<"GameCore::Stopwatch::TimerValueType"> PeekTimer();
    // XP2 declaration 0x2d52610
    // DWARF: static GameCore::Stopwatch::TimerValueType GetTimerDelta(double dFrom);
    static xp2::Type<"GameCore::Stopwatch::TimerValueType"> GetTimerDelta(double dFrom);
private:
    const char * m_szMessage;  // 0x0
    unsigned int m_nID;  // 0x8
    const Types::IOPath * m_szLogFile;  // 0x10
    GameCore::Interfaces::ILogFile1 * m_pkLogFile;  // 0x18
    double m_dtseconds;  // 0x20
    double m_dtsecondsThreshold;  // 0x28
    unsigned int m_logFlags;  // 0x30
    int m_nesting;  // 0x34
    int m_iData0;  // 0x38
    int m_iData1;  // 0x3c
    bool m_bStarted;  // 0x40
    bool m_bDisable;  // 0x41
    bool m_bShowNesting;  // 0x42
    bool m_bSendEvent;  // 0x43
    double m_dStartTime;  // 0x48
    bool ms_bGlobalDisable;
    int ms_iLoggingDepth;
};

} // namespace xp2::GameCore
