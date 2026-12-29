#pragma once

#include "CivTech/Libs/Platform/Common/Platform_Atomics.h"

// Linux XP2 RVA 0x290da30
inline Platform::ReadWriteLock::ReadWriteLock() : m_iLock(0) {}
