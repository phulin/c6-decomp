#pragma once

#include "FAutoArchive.hpp"

// Linux XP2 RVA 0x1fe5c40
inline FAutoArchiveHeader& FAutoArchive::getHeader() { return header; }

// Linux XP2 RVA 0x1fe5c50
inline void FAutoArchiveHeader::SetPriority(byte priority) { m_priority = priority; }
