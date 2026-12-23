#pragma once

#include "Platform/JobSet.hpp"

namespace Platform {

// Linux XP2 RVA 0x2100d30
inline JobSet::JobSet() : m_pTaskArena(nullptr), m_pCurrentTasks(nullptr) {}

} // namespace Platform
