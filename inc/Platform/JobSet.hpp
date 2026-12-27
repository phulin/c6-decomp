#pragma once

#include "Libraries.hpp"

namespace Platform { class Job; }
namespace Platform { struct JobID; }
namespace tbb::interface7 { class task_arena; }

#include "uint32.hpp"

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

} // namespace Platform
