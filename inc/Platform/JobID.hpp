#pragma once

#include "Libraries.hpp"

#include "uint32.hpp"

namespace Platform {

struct JobID {
    const char * m_szName;
    uint32 m_nHash;
    uint32 m_nChannel;
    // XP2 declaration 0x1fe6b00
    JobID(const char * szName, uint32 nChannel);
};

} // namespace Platform
