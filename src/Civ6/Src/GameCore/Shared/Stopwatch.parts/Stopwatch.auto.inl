#pragma once
#include "Civ6/Src/GameCore/Shared/Stopwatch.h"
namespace GameCore {
inline void Stopwatch::SetMessage(const char * value) { m_szMessage = value; }
}
namespace GameCore {
inline double Stopwatch::GetDeltaInSeconds() const { return m_dtseconds; }
}
namespace GameCore {
inline void Stopwatch::SetGlobalDisabled(bool bState) { ms_bGlobalDisable = bState; }
}
namespace GameCore {
inline bool Stopwatch::GetGlobalDisabled() { return ms_bGlobalDisable; }
}
