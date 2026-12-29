#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Civ6/Src/GameCore/Shared/Stopwatch.h"

#include "CivTech/Libs/Platform/Common/Platform_Time.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.parts/Value.inl"
#include "Civ6/Src/GameCore/Shared/Stopwatch.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "CivTech/Libs/Platform/Common/Platform_Time.inl"

namespace GameCore {

static Platform::SimpleTimer ms_kTimer;
static int ms_nesting = 0;
bool Stopwatch::ms_bGlobalDisable = true;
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

// Linux XP2 RVA 0x2d525c0
void Stopwatch::SetGlobalEnabled(bool bState) { ms_bGlobalDisable = !bState; }

// Linux XP2 RVA 0x2d525f0
bool Stopwatch::GetGlobalEnabled() { return !ms_bGlobalDisable; }

// Linux XP2 RVA 0x2d52600
Stopwatch::TimerValueType Stopwatch::PeekTimer() { return ms_kTimer.Peek(); }

// Linux XP2 RVA 0x2d52610
Stopwatch::TimerValueType Stopwatch::GetTimerDelta(double dFrom) {
    return ms_kTimer.Peek() - dFrom;
}

// Linux XP2 RVA 0x2d522f0
void Stopwatch::Log(const char* szMessage, double dtSeconds) {
    bool disabled = m_bDisable;
    disabled |= ms_bGlobalDisable;
    if (disabled || !(dtSeconds >= m_dtsecondsThreshold)) return;
    if (ms_iLoggingDepth != -1 && m_nesting > ms_iLoggingDepth) return;

    const ::Types::IOPath* fileName = m_szLogFile ? m_szLogFile : L"gamecore_stopwatch.csv";
    auto* log = m_pkLogFile;
    if (!log && fileName) log = Context::Globals::GetLogging()->GetLogFile(fileName, m_logFlags, nullptr);
    if (log) {
        if (m_bShowNesting) {
            static const char ms_nestingOffset[] = ",,,,,,,,,,,,,,,,,,,,";
            if (m_nesting)
                log->Message("%f, %s,%s %f\r\n", m_dStartTime, szMessage,
                             m_nesting < 20 ? &ms_nestingOffset[20 - m_nesting] : ms_nestingOffset, dtSeconds);
            else
                log->Message("%f, %s, %f\r\n", m_dStartTime, szMessage, dtSeconds);
        } else {
            log->Message("%f, %s, %f\r\n", m_dStartTime, szMessage, dtSeconds);
        }
    }
    if (m_bSendEvent)
        Reporting::Event::Send(0x431bb9e4u, Reporting::Value(0x7607319au, szMessage),
                               Reporting::Value(0x627be355u, static_cast<float>(dtSeconds)),
                               Reporting::Value(0xebe79863u, m_nesting), Reporting::Value(0xee2c9cc5u, m_nID),
                               Reporting::Value(0x130801b7u, m_iData0), Reporting::Value(0x640f3121u, m_iData1));
}

// Linux XP2 RVA 0x2d525d0
void Stopwatch::SetLoggingDepth(int iDepth) {
    ms_iLoggingDepth = iDepth;
}

// Linux XP2 RVA 0x2d525a0
double Stopwatch::GetDeltaInSeconds() const { return m_dtseconds; }

// Linux XP2 RVA 0x2d525b0
void Stopwatch::SetGlobalDisabled(bool bState) { ms_bGlobalDisable = bState; }

// Linux XP2 RVA 0x2d525e0
bool Stopwatch::GetGlobalDisabled() { return ms_bGlobalDisable; }

} // namespace GameCore
