#pragma once

#include "Platform/JobListHandle.hpp"
#include "Platform/JobID.hpp"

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
