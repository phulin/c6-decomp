#include "Platform/JobSet.hpp"

#include <future>
#include <utility>
#include <vector>

namespace Platform {

// Civ6 VA 0x3c3f67b binds a borrowed job to a stable task address. At
// 0x3c3ff04 both links are cleared *before* entering the virtual call.
class JobTask {
public:
    JobTask(Job* job, JobSet* set, JobID id) : job(job) {
        job->task = this;
        job->jobSet = set;
        job->id = id;
    }
    ~JobTask() {
        if (job) detach();
    }

    void execute(std::uint32_t thread) {
        detach()->Execute(thread);
    }

    Job* detach() {
        job->task = nullptr;
        job->jobSet = nullptr;
        return std::exchange(job, nullptr);
    }
    Job* job;
};

} // namespace Platform

namespace Simulation {

struct JobList {
    std::vector<std::unique_ptr<Platform::JobTask>> tasks;
};

void AiJobList::clear() noexcept {
    Platform::JobManager::FreeJobList(std::exchange(handle, 0));
}

JobSubmission::JobSubmission(Platform::JobListHandle& handle) noexcept
    : handle(handle), previous(handle ? reinterpret_cast<JobList*>(handle)->tasks.size() : 0) {}

JobSubmission::~JobSubmission() {
    // SpawnList takes the entire list even on a partial launch failure.
    // Only shrink a list that still contains our unspawned tasks.
    if (!handle) return;
    auto& tasks = reinterpret_cast<JobList*>(handle)->tasks;
    while (tasks.size() > previous) tasks.pop_back();
}

struct JobArena {
    std::vector<std::future<void>> workers;
};

} // namespace Simulation

namespace Platform {

// Linux XP2 RVA 0x2100d30
JobSet::JobSet() : arena{}, active{} {}

// Linux XP2 RVA 0x2101890
JobSet::~JobSet() {
    JobManager::DestroyJobSet(this);
}

// Linux XP2 RVA 0x2103fc0
void JobSet::Wait(const char* name, unsigned int channel) {
    JobManager::Wait(this, JobID(name, channel));
}

JobListHandle JobManager::CreateJobList() {
    return reinterpret_cast<JobListHandle>(new Simulation::JobList);
}

void JobManager::FreeJobList(JobListHandle handle) {
    delete reinterpret_cast<Simulation::JobList*>(handle);
}

// Linux Civ6 VA 0x3c3f1bb
// A list and its jobs belong to one GlobalAi.
void JobManager::PushJobOntoList(JobListHandle handle, Job* job, JobSet* set, JobID id) {
    if (!set->arena) set->arena = std::make_unique<Simulation::JobArena>();
    auto& tasks = reinterpret_cast<Simulation::JobList*>(handle)->tasks;
    tasks.push_back(std::make_unique<JobTask>(job, set, id));
}

// Linux Civ6 VA 0x3c3f226
// The host hands the ready list to TBB. The standalone host uses
// asynchronous workers with IDs local to this set's outstanding work.
void JobManager::SpawnList(JobListHandle handle) {
    auto tasks = std::exchange(reinterpret_cast<Simulation::JobList*>(handle)->tasks, {});
    if (tasks.empty()) return;
    auto* set = tasks.front()->job->jobSet;
    set->active = set->arena.get();
    auto& workers = set->active->workers;
    workers.reserve(workers.size() + tasks.size());
    for (auto& task : tasks) {
        workers.push_back(std::async(std::launch::async,
            [task = std::move(task), thread = std::uint32_t(workers.size())] {
                task->execute(thread);
            }));
    }
}

// Linux Civ6 VA 0x3c3f0ee
// The host waits only for spawned work. Join all batches before
// propagating a worker failure, so callers can safely destroy borrowed jobs.
void JobManager::Wait(JobSet* set, JobID) {
    if (!set->active) return;
    auto workers = std::exchange(set->active->workers, {});
    for (auto& worker : workers) worker.wait();
    set->active = nullptr;
    for (auto& worker : workers) worker.get();
}

void JobManager::DestroyJobSet(JobSet* set) {
    // Destruction of the async futures joins any outstanding workers.
    set->arena.reset();
    set->active = nullptr;
}

} // namespace Platform

namespace Simulation {

AiJobList::~AiJobList() { clear(); }

} // namespace Simulation
