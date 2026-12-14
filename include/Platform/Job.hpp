#pragma once

#include <cstdint>

namespace Platform {

class JobTask;
class JobSet;

// XP2 DWARF 0xa57d8, Platform_JobManager.h.
struct JobID {
    // Linux XP2 RVA 0x1fe6b00
    JobID(const char* szName, std::uint32_t nChannel)
        : m_szName(szName ? szName : "<Null Job Name>"), m_nHash(0), m_nChannel(nChannel) {}

    const char* m_szName;
    std::uint32_t m_nHash;
    std::uint32_t m_nChannel;
};

class Job {
public:
    // Linux XP2 RVA 0x1fe2190
    Job() : task(nullptr), jobSet(nullptr), id(nullptr, 0) {}

    // Linux Civ6 0x3c3c9cc. The host destructor only restores the base vptr.
    virtual ~Job() = default;
    virtual void Execute(std::uint32_t nThreadID) = 0;

private:
    friend struct JobLifetimeTest;
    friend struct JobDispatchTest;
    friend class JobTask;
    friend class JobManager;

    // XP2 only forward declares Job in DWARF. The host binds these three
    // members at 0x3c3f6d9 and clears both links in JobTask::execute.
    JobTask* task;   // 0x08
    JobSet* jobSet;  // 0x10
    JobID id;        // 0x18
};

} // namespace Platform
