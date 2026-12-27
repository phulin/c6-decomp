#pragma once

#include "Libraries.hpp"

#include "Platform/JobID.hpp"

#include "Platform/JobID.hpp"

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
    virtual ~Job() = default;
    virtual void Execute(unsigned int nThreadID) = 0;

private:
    JobTask* task;
    JobSet* jobSet;
    JobID id;
};

C6_ASSERT(sizeof(Job) == 0x28);

} // namespace Platform

