#pragma once

#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"

namespace Platform {

class Job;
class JobSet;

class JobManager {
public:
    static JobListHandle CreateJobList();
    static void FreeJobList(JobListHandle);
    static void PushJobOntoList(JobListHandle, Job*, JobSet*, JobID);
    static void SpawnList(JobListHandle);
    static void DestroyJobSet(JobSet*);
    static void Wait(JobSet*, JobID);
};

} // namespace Platform
