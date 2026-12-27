#include "Platform/JobSet.inl"
#include "Platform/JobID.hpp"
#include "au/Platform/JobSet.cpp.h"

namespace Platform {

// The host supplies the job manager entry point.
class JobManager {
public:
    static void DestroyJobSet(JobSet*);
    static void Wait(JobSet*, JobID);
};

// Linux XP2 RVA 0x2101890
JobSet::~JobSet() {
    JobManager::DestroyJobSet(this);
}

// Linux XP2 RVA 0x2103fc0
void JobSet::Wait(const char* name, uint32 channel) {
    JobManager::Wait(this, JobID(name, channel));
}

} // namespace Platform
