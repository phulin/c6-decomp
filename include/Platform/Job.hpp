#pragma once

#include <cstdint>

namespace Platform {

class JobTask;
class JobSet;

// XP2 DWARF 0xa57d8, Platform_JobManager.h.
struct JobID {
    JobID(const char* szName, std::uint32_t nChannel);

    const char* m_szName;
    std::uint32_t m_nHash;
    std::uint32_t m_nChannel;
};

class Job {
public:
    Job();
    // Linux XP2 RVA 0x2048fb0
    Job(const Job&) = default;
    // Linux XP2 RVA 0x203d010
    Job& operator=(const Job&) = default;

    // Linux Civ6 VA 0x3c3c9cc
    // The host destructor only restores the base vptr.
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
