#include "Platform/JobSet.hpp"

namespace Platform {

// The host supplies the job manager entry point.
class JobManager {
public:
    static void DestroyJobSet(JobSet*);
};

// Linux XP2 RVA 0x2101890
JobSet::~JobSet() {
    JobManager::DestroyJobSet(this);
}

} // namespace Platform
