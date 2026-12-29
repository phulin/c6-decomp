#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Interfaces { class ILogFile1; }

#include "CivTech/Libs/Types/Types_IOPath.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore {

class Stopwatch {
    enum  { DEFAULT_ID = 0, };
    using TimerValueType = double;
    const char * m_szMessage;
    uint m_nID;
    const ::Types::IOPath * m_szLogFile;
    GameCore::Interfaces::ILogFile1 * m_pkLogFile;
    double m_dtseconds;
    double m_dtsecondsThreshold;
    uint m_logFlags;
    int m_nesting;
    int m_iData0;
    int m_iData1;
    bool m_bStarted;
    bool m_bDisable;
    bool m_bShowNesting;
    bool m_bSendEvent;
    double m_dStartTime;
    static bool ms_bGlobalDisable;
    static int ms_iLoggingDepth;
public:
    // XP2 declaration 0x2d520f0
    Stopwatch(const char * szMessage, const uint nID, const ::Types::IOPath * szLogFile, uint logFlags, bool bDisable, bool bShowNesting);
    // XP2 declaration 0x2d52180
    Stopwatch(double dtsecondsThreshold, const char * szMessage, const uint nID, const ::Types::IOPath * szLogFile, uint logFlags, bool bDisable, bool bShowNesting);
    // XP2 declaration 0x2d521d0
    Stopwatch(GameCore::Interfaces::ILogFile1 * pkLogFile, const char * szMessage, const uint nID, bool bDisable, bool bShowNesting);
    // XP2 declaration 0x2d52230
    Stopwatch(double dtsecondsThreshold, GameCore::Interfaces::ILogFile1 * pkLogFile, const char * szMessage, const uint nID, bool bDisable, bool bShowNesting);
    // XP2 declaration 0x2d52290
    ~Stopwatch();
    // XP2 declaration 0x2d52150
    void Start();
    // XP2 declaration 0x2d522b0
    void End();
    // XP2 declaration 0x2b5cb20
    void SetMessage(const char * szMessage);
    // XP2 declaration 0x2d525a0
    double GetDeltaInSeconds() const;
    // XP2 declaration 0x2a0d780
    void SetDisabled(bool bState);
    void SetEnabled(bool);
    void SetThreshold(double);
    uint GetID() const;
    void SetID(uint);
    int GetData0() const;
    // XP2 declaration 0x2b5cb30
    void SetData0(int iData);
    int GetData1() const;
    void SetData1(int);
    void SendEventOnCompletion(bool);
    // XP2 declaration 0x2d525b0
    static void SetGlobalDisabled(bool bState);
    // XP2 declaration 0x2d525c0
    static void SetGlobalEnabled(bool bState);
    // XP2 declaration 0x2d525e0
    static bool GetGlobalDisabled();
    // XP2 declaration 0x2d525f0
    static bool GetGlobalEnabled();
    // XP2 declaration 0x2d52600
    static GameCore::Stopwatch::TimerValueType PeekTimer();
    // XP2 declaration 0x2d52610
    static GameCore::Stopwatch::TimerValueType GetTimerDelta(double dFrom);
    // XP2 declaration 0x2d525d0
    static void SetLoggingDepth(int iDepth);
protected:
    // XP2 declaration 0x2d522f0
    void Log(const char * szMessage, double dtSeconds);
};

inline void Stopwatch::SetMessage(const char * value) { m_szMessage = value; }
}

namespace GameCore {

// Linux XP2 RVA 0x2a0d780
inline void Stopwatch::SetDisabled(bool bState) { m_bDisable = bState; }

// Linux XP2 RVA 0x2b5cb30
inline void Stopwatch::SetData0(int value) { m_iData0 = value; }

} // namespace GameCore
