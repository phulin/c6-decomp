#pragma once

#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"

namespace Platform {

// Linux XP2 RVA 0x2100d30
inline JobSet::JobSet() : m_pTaskArena(nullptr), m_pCurrentTasks(nullptr) {}

} // namespace Platform
