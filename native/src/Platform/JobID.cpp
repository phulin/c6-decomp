#include "Platform/JobID.hpp"

// Linux XP2 RVA 0x1fe6b00
Platform::JobID::JobID(const char* name, uint32 channel)
    : m_szName(name ? name : "<Null Job Name>"), m_nHash(0), m_nChannel(channel) {}
