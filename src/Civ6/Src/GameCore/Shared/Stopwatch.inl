#pragma once

#include "Civ6/Src/GameCore/Shared/Stopwatch.h"
namespace GameCore {
inline void Stopwatch::SetMessage(const char * value) { m_szMessage = value; }
}

namespace GameCore {

// Linux XP2 RVA 0x2a0d780
inline void Stopwatch::SetDisabled(bool bState) { m_bDisable = bState; }

// Linux XP2 RVA 0x2b5cb30
inline void Stopwatch::SetData0(int value) { m_iData0 = value; }

} // namespace GameCore
