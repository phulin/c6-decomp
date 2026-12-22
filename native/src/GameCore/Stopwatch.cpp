#include "GameCore/Stopwatch.hpp"

#include "Platform/SimpleTimer.hpp"

namespace GameCore {

static Platform::SimpleTimer ms_kTimer;
static int ms_nesting = 0;
bool Stopwatch::ms_bGlobalDisable = false;
int Stopwatch::ms_iLoggingDepth = -1;

// Linux XP2 RVA 0x2d520f0
Stopwatch::Stopwatch(const char * szMessage, const uint nID, const ::Types::IOPath * szLogFile,
                     uint logFlags, bool bDisable, bool bShowNesting)
    : m_szMessage(szMessage), m_nID(nID), m_szLogFile(szLogFile), m_pkLogFile(nullptr),
      m_dtseconds(0.0), m_dtsecondsThreshold(-1.0), m_logFlags(logFlags),
      m_iData0(0), m_iData1(0), m_bDisable(bDisable),
      m_bShowNesting(bShowNesting) {
    m_nesting = ms_nesting;
    ++ms_nesting;
    m_bSendEvent = nID != 0;
    Start();
}

// Linux XP2 RVA 0x2d52180
Stopwatch::Stopwatch(double dtsecondsThreshold, const char * szMessage, const uint nID,
                     const ::Types::IOPath * szLogFile, uint logFlags, bool bDisable,
                     bool bShowNesting)
    : m_szMessage(szMessage), m_nID(nID), m_szLogFile(szLogFile), m_pkLogFile(nullptr),
      m_dtseconds(0.0), m_dtsecondsThreshold(dtsecondsThreshold), m_logFlags(logFlags),
      m_iData0(0), m_iData1(0), m_bDisable(bDisable),
      m_bShowNesting(bShowNesting) {
    m_nesting = ms_nesting;
    ++ms_nesting;
    m_bSendEvent = nID != 0;
    Start();
}

// Linux XP2 RVA 0x2d521d0
Stopwatch::Stopwatch(GameCore::Interfaces::ILogFile1 * pkLogFile, const char * szMessage,
                     const uint nID, bool bDisable, bool bShowNesting)
    : m_szMessage(szMessage), m_nID(nID), m_szLogFile(nullptr), m_pkLogFile(pkLogFile),
      m_dtseconds(0.0), m_dtsecondsThreshold(-1.0), m_logFlags(0), m_iData0(0), m_iData1(0), m_bDisable(bDisable), m_bShowNesting(bShowNesting) {
    m_nesting = ms_nesting;
    ++ms_nesting;
    m_bSendEvent = nID != 0;
    Start();
}

// Linux XP2 RVA 0x2d52230
Stopwatch::Stopwatch(double dtsecondsThreshold, GameCore::Interfaces::ILogFile1 * pkLogFile,
                     const char * szMessage, const uint nID, bool bDisable, bool bShowNesting)
    : m_szMessage(szMessage), m_nID(nID), m_szLogFile(nullptr), m_pkLogFile(pkLogFile),
      m_dtseconds(0.0), m_dtsecondsThreshold(dtsecondsThreshold), m_logFlags(0),
      m_iData0(0), m_iData1(0), m_bDisable(bDisable),
      m_bShowNesting(bShowNesting) {
    m_nesting = ms_nesting;
    ++ms_nesting;
    m_bSendEvent = nID != 0;
    Start();
}

// Linux XP2 RVA 0x2d52290
Stopwatch::~Stopwatch() {
    End();
    --ms_nesting;
}

// Linux XP2 RVA 0x2d52150
void Stopwatch::Start() {
    bool disabled = m_bDisable;
    disabled |= ms_bGlobalDisable;
    if (disabled) return;
    m_dStartTime = ms_kTimer.Peek();
    m_bStarted = true;
}

// Linux XP2 RVA 0x2d522b0
void Stopwatch::End() {
    bool disabled = m_bDisable;
    disabled |= ms_bGlobalDisable;
    if (disabled || !m_bStarted) return;
    m_dtseconds = ms_kTimer.Peek() - m_dStartTime;
    Log(m_szMessage, m_dtseconds);
}

// Linux XP2 RVA 0x2b5cb20
void Stopwatch::SetMessage(const char * value) { m_szMessage = value; }

// Linux XP2 RVA 0x2b5cb30
void Stopwatch::SetData0(int value) { m_iData0 = value; }

// Linux XP2 RVA 0x2d525a0
double Stopwatch::GetDeltaInSeconds() const { return m_dtseconds; }

// Linux XP2 RVA 0x2d525b0
void Stopwatch::SetGlobalDisabled(bool bState) { ms_bGlobalDisable = bState; }

// Linux XP2 RVA 0x2d525c0
void Stopwatch::SetGlobalEnabled(bool bState) { ms_bGlobalDisable = !bState; }

// Linux XP2 RVA 0x2d525e0
bool Stopwatch::GetGlobalDisabled() { return ms_bGlobalDisable; }

// Linux XP2 RVA 0x2d525f0
bool Stopwatch::GetGlobalEnabled() { return !ms_bGlobalDisable; }

// Linux XP2 RVA 0x2d52600
Stopwatch::TimerValueType Stopwatch::PeekTimer() { return ms_kTimer.Peek(); }

// Linux XP2 RVA 0x2d52610
Stopwatch::TimerValueType Stopwatch::GetTimerDelta(double dFrom) {
    return ms_kTimer.Peek() - dFrom;
}

} // namespace GameCore
