#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"

namespace Platform {

// Linux Civ6 VA 0x3c3c9cc

Job::~Job() = default;
}

#ifdef _MSC_VER
#include "CivTech/Libs/Platform/Windows/Platform_System.h"
#endif

namespace Platform {

#ifdef _MSC_VER
// Windows XP2 0x992160 through 0x99230a forward to the host job manager.
static std::atomic<decltype(&JobManager::CreateJobList)> createList{nullptr};
static std::atomic<decltype(&JobManager::FreeJobList)> freeList{nullptr};
static std::atomic<decltype(&JobManager::PushJobOntoList)> pushJob{nullptr};
static std::atomic<decltype(&JobManager::SpawnList)> spawnList{nullptr};
static std::atomic<decltype(&JobManager::DestroyJobSet)> destroySet{nullptr};
static std::atomic<decltype(&JobManager::Wait)> waitForJob{nullptr};

JobListHandle JobManager::CreateJobList() {
    return ResolveHostFunction(createList, "EXP_JobManager_CreateJobList")();
}

void JobManager::FreeJobList(JobListHandle list) {
    ResolveHostFunction(freeList, "EXP_JobManager_FreeJobList")(list);
}

void JobManager::PushJobOntoList(JobListHandle list, Job* job, JobSet* set, JobID id) {
    auto push = ResolveHostFunction(pushJob, "EXP_JobManager_PushJobOntoList");
    push(list, job, set, id);
}

void JobManager::SpawnList(JobListHandle list) {
    ResolveHostFunction(spawnList, "EXP_JobManager_SpawnList")(list);
}

void JobManager::DestroyJobSet(JobSet* set) {
    if (set) ResolveHostFunction(destroySet, "EXP_JobManager_DestroyJobSet")(set);
}

void JobManager::Wait(JobSet* set, JobID id) {
    auto wait = ResolveHostFunction(waitForJob, "EXP_JobManager_Wait");
    wait(set, id);
}
#endif

} // namespace Platform
