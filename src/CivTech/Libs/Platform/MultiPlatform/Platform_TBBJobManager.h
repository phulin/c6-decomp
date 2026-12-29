#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"

namespace Platform {

class JobTask;
class JobSet;

// XP2 Platform_TBBJobManager.h:30,37, copy at RVA 0x2048fb0.
// Civ6 VA 0x3c3f6d9 binds the two task links and the ID. Field names
// and access follow the reconstruction in include/Platform/Job.hpp.
class Job {
public:
    // XP2 declaration 0x1fe2190
    Job();
    // XP2 declaration 0x2048fb0
    Job(const Job&);
    // XP2 declaration 0x203d010
    Job& operator=(const Job&);
    virtual ~Job();
    virtual void Execute(unsigned int nThreadID) = 0;

private:
    JobTask* task;
    JobSet* jobSet;
    JobID id;
};

C6_ASSERT(sizeof(Job) == 0x28);

} // namespace Platform

namespace Platform { class Job; }
namespace Platform { struct JobID; }
namespace tbb::interface7 { class task_arena; }

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace Platform {

class JobSet {
public:
    tbb::interface7::task_arena * m_pTaskArena;
    tbb::interface7::task_arena * m_pCurrentTasks;
    // XP2 declaration 0x2100d30
    JobSet();
    // XP2 declaration 0x2101890
    ~JobSet();
    void AddJob(::Platform::Job *, const char *, uint32);
    void AddJob(::Platform::Job *, ::Platform::JobID);
    void Wait(::Platform::JobID);
    // XP2 declaration 0x2103fc0
    void Wait(const char * pName, uint32 nChannel);
};

// Linux XP2 RVA 0x2100d30
inline JobSet::JobSet() : m_pTaskArena(nullptr), m_pCurrentTasks(nullptr) {}

} // namespace Platform

namespace Platform {
inline Job::Job() : task(nullptr), jobSet(nullptr), id(nullptr, 0) {}
}
namespace Platform {
inline Job::Job(const Job&) = default;
}
namespace Platform {
inline Job& Job::operator=(const Job&) = default;
}

namespace Platform {

// Linux XP2 RVA 0x2101890
inline JobSet::~JobSet() {
    JobManager::DestroyJobSet(this);
}

// Linux XP2 RVA 0x2103fc0
inline void JobSet::Wait(const char* name, uint32 channel) {
    JobManager::Wait(this, JobID(name, channel));
}

} // namespace Platform
