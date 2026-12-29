#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Platform {

using JobListHandle = uintptr_t;

} // namespace Platform

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace Platform {

struct JobID {
    const char * m_szName;
    uint32 m_nHash;
    uint32 m_nChannel;
    // XP2 declaration 0x1fe6b00
    JobID(const char * szName, uint32 nChannel);
};

} // namespace Platform

inline Platform::JobID::JobID(const char* name, uint32 channel)
    : m_szName(name ? name : "<Null Job Name>"), m_nHash(0), m_nChannel(channel) {}
