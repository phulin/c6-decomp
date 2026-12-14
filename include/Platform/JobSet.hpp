#pragma once

#include "Platform/Job.hpp"
#include "XP2/Types.hpp"

#include <cstddef>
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

struct JobList;

// Scope one submitting caller's additions through RunJobs. Destruction
// cancels any still-queued additions before their borrowed jobs go away.
class JobSubmission {
public:
    explicit JobSubmission(Platform::JobListHandle) noexcept;
    JobSubmission(const JobSubmission&) = delete;
    JobSubmission& operator=(const JobSubmission&) = delete;
    ~JobSubmission();

private:
    JobList& list;
    std::size_t previous;
};

// Standalone AI clients also submit before Initialize. Keep the list handle
// stable across activations but release its queued work at Uninitialize.
struct AiJobList {
    Platform::JobListHandle handle = Platform::JobManager::CreateJobList();
    AiJobList() = default;
    void clear() noexcept;
    AiJobList(const AiJobList&) = delete;
    AiJobList& operator=(const AiJobList&) = delete;
    ~AiJobList() { Platform::JobManager::FreeJobList(handle); }
};

} // namespace Simulation
