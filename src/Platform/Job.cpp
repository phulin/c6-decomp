#include "Platform/Job.hpp"

namespace Platform {

// Linux XP2 RVA 0x1fe6b00
JobID::JobID(const char* szName, std::uint32_t nChannel)
    : m_szName(szName ? szName : "<Null Job Name>"), m_nHash(0), m_nChannel(nChannel) {}

// Linux XP2 RVA 0x1fe2190
Job::Job() : task(nullptr), jobSet(nullptr), id(nullptr, 0) {}

} // namespace Platform
