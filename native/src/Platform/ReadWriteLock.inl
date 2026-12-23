#pragma once

#include "Platform/ReadWriteLock.hpp"

// Linux XP2 RVA 0x290da30
inline Platform::ReadWriteLock::ReadWriteLock() : m_iLock(0) {}
