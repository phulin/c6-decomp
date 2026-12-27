#pragma once
#include "Platform/JobID.hpp"
inline Platform::JobID::JobID(const char* name, uint32 channel)
    : m_szName(name ? name : "<Null Job Name>"), m_nHash(0), m_nChannel(channel) {}
