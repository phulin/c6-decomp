#pragma once

#include "Platform/Job.hpp"
#include "XP2/Types.hpp"

#include <memory>

namespace Simulation {
struct JobArena;
}

namespace Platform {

class JobManager {
public:
    static JobListHandle CreateJobList();
    static void FreeJobList(JobListHandle);
    static void PushJobOntoList(JobListHandle, Job*, JobSet*, JobID);
    static void SpawnList(JobListHandle);
    static void Wait(JobSet*, JobID);
    static void DestroyJobSet(JobSet*);
};

class JobSet {
public:
    JobSet();
    ~JobSet();
    JobSet(const JobSet&) = delete;
    JobSet& operator=(const JobSet&) = delete;
    void Wait(const char*, unsigned int);

private:
    friend class JobManager;
    std::unique_ptr<Simulation::JobArena> arena;
    Simulation::JobArena* active;
};

} // namespace Platform

namespace Simulation {

// GlobalAi::Initialize and Uninitialize are still pending. Own their host
// list for the lifetime of each standalone AI instance.
struct AiJobList {
    Platform::JobListHandle handle = Platform::JobManager::CreateJobList();
    AiJobList() = default;
    AiJobList(const AiJobList&) = delete;
    AiJobList& operator=(const AiJobList&) = delete;
    ~AiJobList() { Platform::JobManager::FreeJobList(handle); }
};

} // namespace Simulation
