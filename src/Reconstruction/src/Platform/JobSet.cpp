#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.inl"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.inl"

#include "Reconstruction/src/Platform/JobManager.hpp"
#ifdef _MSC_VER
#include "Reconstruction/src/Platform/Host.hpp"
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

// Linux XP2 RVA 0x2101890
JobSet::~JobSet() {
    JobManager::DestroyJobSet(this);
}

// Linux XP2 RVA 0x2103fc0
void JobSet::Wait(const char* name, uint32 channel) {
    JobManager::Wait(this, JobID(name, channel));
}

} // namespace Platform
