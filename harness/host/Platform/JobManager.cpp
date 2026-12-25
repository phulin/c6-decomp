#include "Platform/Job.hpp"
#include "Platform/JobListHandle.hpp"
#include "Platform/JobSet.hpp"
#include "Platform/Memory.hpp"
#include "Platform/SpinLock.inl"
#include "Windows/Interlocked.hpp"
#include "Windows/Thread.hpp"

#define TBB_PREVIEW_LOCAL_OBSERVER 1
#include <tbb/task.h>
#include <tbb/task_arena.h>
#include <tbb/task_scheduler_init.h>
#include <tbb/task_scheduler_observer.h>

#include <cstddef>
#include <cstdint>

#define SOURCE "../../Public/Mac/../../../CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.cpp"

namespace Platform {

int snprintf(char* destination, std::size_t size, const char* format, ...);
void SetCurrentThreadName(const char* name);

thread_local int g_ThreadID;

class JobManager {
public:
    struct JobManagerDesc {
        unsigned threads;
    };

    static void DestroyJobSet(JobSet* set);
    static void Wait(JobSet* set, JobID id);
    static void AddJob(Job* job, JobSet* set, JobID id);
    static void PushJobOntoList(JobListHandle handle, Job* job, JobSet* set, JobID id);
    static void SpawnList(JobListHandle handle);
    static JobListHandle CreateJobList();
    static void FreeJobList(JobListHandle handle);
    static void Initialize(unsigned threads);
    static bool Initialize(const JobManagerDesc& description);
    static void Destroy();
    static void RegisterMasterThread();
    static bool IsInitialized();
    static bool HasParallelFor();
    static int GetLocalThreadID();
    static int GetNumberThreads();
    static int GetTaskWorkerCount();
    static int GetNumberQueues();

private:
    static void Prepare(JobSet* set);
    static void Bind(Job* job, JobSet* set, JobID id);
};

class JobTask : public tbb::task {
public:
    explicit JobTask(Job* job) : job(job) {}
    tbb::task* execute() override;
    JobSet* jobSet() const { return job->jobSet; }

private:
    Job* job;
};

struct JobList : tbb::task_list {};

template<class T, unsigned Capacity>
class Pool {
    struct Item {
        T value;
        Item* next = nullptr;
        bool used = false;
    };

    SpinLock lock;
    alignas(64) Item* used = nullptr;
    Item* free = nullptr;
    Item items[Capacity];

public:
    Pool();
    T& operator[](unsigned index) { return items[index].value; }

    [[gnu::always_inline]] unsigned Allocate() {
        ScopedSpinLock scope(lock);
        Item* item = free;
        if (!item) return 0;
        free = item->next;
        item->used = true;
        item->next = used;
        used = item;
        return static_cast<unsigned>(item - items) + 1;
    }

    bool IsUsed(unsigned index) const { return index < Capacity && items[index].used; }

    [[gnu::always_inline]] void Free(unsigned index) {
        if (!IsUsed(index)) return;
        Item* item = &items[index];
        ScopedSpinLock scope(lock);
        Item* previous = nullptr;
        Item* current = used;
        while (current && current != item) {
            previous = current;
            current = current->next;
        }
        if (current) {
            if (previous) previous->next = current->next;
            else used = current->next;
        }
        item->used = false;
        item->value.clear();
        item->next = free;
        free = item;
    }
};

// Linux Civ6 VA 0x3c3fbd6
template<class T, unsigned Capacity>
Pool<T, Capacity>::Pool() {
    for (unsigned index = 0; index < Capacity - 1; ++index) items[index].next = &items[index + 1];
    free = items;
    items[Capacity - 1].next = nullptr;
}

// Gives each TBB worker a number and a name.
class ThreadIdObserver : public tbb::task_scheduler_observer {
public:
    explicit ThreadIdObserver(unsigned threads);
    void on_scheduler_entry(bool worker) override;
    // Linux Civ6 VA 0x3c3fda8
    void InitializeCurrentThread(unsigned id) {
        g_ThreadID = id;
        void* thread = GetCurrentThread_Win32();
        SetThreadIdealProcessor(thread, id);
        SetThreadPriority(thread, 1);
    }
    void InitializeWorkerThread();

private:
    unsigned threads;
    alignas(64) volatile std::int32_t workers;
};

class ThreadSchedulerInit : public tbb::task_scheduler_init {
public:
    explicit ThreadSchedulerInit(unsigned threads);

private:
    ThreadIdObserver observer;
};

namespace {

Pool<JobList, 64> lists;
ThreadSchedulerInit* scheduler;
unsigned threadCount;

} // namespace

// Linux Civ6 VA 0x3c3f049
void JobManager::DestroyJobSet(JobSet* set) {
    if (scheduler) {
        if (set->m_pCurrentTasks) {
            set->m_pCurrentTasks->wait_until_empty();
            set->m_pCurrentTasks = nullptr;
        }
        if (set->m_pTaskArena) {
            set->m_pTaskArena->terminate();
            delete set->m_pTaskArena;
        }
    } else if (set->m_pTaskArena) {
        delete set->m_pTaskArena;
        set->m_pTaskArena = nullptr;
    }
    set->m_pTaskArena = nullptr;
    set->m_pCurrentTasks = nullptr;
}

// Linux Civ6 VA 0x3c3f0ee
void JobManager::Wait(JobSet* set, JobID) {
    if (set->m_pCurrentTasks) {
        set->m_pCurrentTasks->wait_until_empty();
        set->m_pCurrentTasks = nullptr;
    }
}

// Linux Civ6 VA 0x3c3f10f
void JobManager::AddJob(Job* job, JobSet* set, JobID id) {
    Prepare(set);
    Bind(job, set, id);
    tbb::task& task = *job->task;
    set->m_pCurrentTasks->spawn(task);
}

// Linux Civ6 VA 0x3c3f1bb
void JobManager::PushJobOntoList(JobListHandle handle, Job* job, JobSet* set, JobID id) {
    Prepare(set);
    Bind(job, set, id);
    lists[static_cast<unsigned>(handle) - 1].push_back(*job->task);
}

// tbb::task_list with its fields readable, to append with checks in between.
struct TaskListLayout {
    tbb::task* first;
    tbb::task** next;
};
static_assert(sizeof(TaskListLayout) == sizeof(tbb::task_list), "tbb::task_list layout");

// The task_prefix fields just before a task.
inline tbb::task*& NextTask(tbb::task& task) { return reinterpret_cast<tbb::task**>(&task)[-1]; }
#define TASK_STATE(task) (reinterpret_cast<const unsigned char*>(&(task))[-12])

// Civ6 keeps a branch for each of the two checks on `set`: the first ends the
// block before `set` is updated, the second separates clearing the task's link
// from appending the task.
// Linux Civ6 VA 0x3c3f226
void JobManager::SpawnList(JobListHandle handle) {
    tbb::task_list ready;
    TaskListLayout& tail = reinterpret_cast<TaskListLayout&>(ready);
    JobList& list = lists[static_cast<unsigned>(handle) - 1];
    JobSet* set = nullptr;
    while (!list.empty()) {
        tbb::task& task = list.pop_front();
        if (task.ref_count() == 0) {
            JobSet* owner = static_cast<JobTask&>(task).jobSet();
            JobSet* const previous = set;
            // All jobs on a list belong to one set.
            if (owner == set) __builtin_assume(true);
            else __builtin_assume(!set);
            if (!set) set = owner;
            NextTask(task) = nullptr;
            __builtin_assume(TASK_STATE(task) == tbb::task::allocated);
            if (previous) __builtin_assume(owner == previous);
            *tail.next = &task;
            tail.next = &NextTask(task);
        }
    }
    if (!ready.empty()) set->m_pCurrentTasks->spawn(ready);
}
#undef TASK_STATE

// Linux Civ6 VA 0x3c3f2ce
JobListHandle JobManager::CreateJobList() { return lists.Allocate(); }

// Linux Civ6 VA 0x3c3f330
void JobManager::FreeJobList(JobListHandle handle) {
    if (handle) lists.Free(static_cast<unsigned>(handle) - 1);
}

// Linux Civ6 VA 0x3c3f3f2
void JobManager::Initialize(unsigned threads) {
    if (threads > 32) threads = 32;
    scheduler = new (GetMemBlockType(), SOURCE, 0x205, 14, 0) ThreadSchedulerInit(threads);
    threadCount = threads;
}

// Linux Civ6 VA 0x3c3f474
bool JobManager::Initialize(const JobManagerDesc& description) {
    Initialize(description.threads);
    return true;
}

// Linux Civ6 VA 0x3c3f480
void JobManager::Destroy() {
    delete scheduler;
    scheduler = nullptr;
    threadCount = 0;
}

// Linux Civ6 VA 0x3c3f4bd
void JobManager::RegisterMasterThread() {}

// Linux Civ6 VA 0x3c3f5c6
bool JobManager::IsInitialized() { return scheduler != nullptr; }

// Linux Civ6 VA 0x3c3f5d2
bool JobManager::HasParallelFor() { return true; }

// Linux Civ6 VA 0x3c3f5d5
int JobManager::GetLocalThreadID() { return g_ThreadID; }

// Linux Civ6 VA 0x3c3f5ea
int JobManager::GetNumberThreads() { return threadCount; }

// Linux Civ6 VA 0x3c3f5f1
int JobManager::GetTaskWorkerCount() { return 0; }

// Linux Civ6 VA 0x3c3f5f4
int JobManager::GetNumberQueues() { return 0; }

void JobManager::Prepare(JobSet* set) {
    if (!set->m_pCurrentTasks) {
        if (!set->m_pTaskArena) {
            set->m_pTaskArena = new (GetMemBlockType(), SOURCE, 0x1ae, 14, 0) tbb::task_arena(threadCount);
            set->m_pTaskArena->initialize();
        }
        set->m_pCurrentTasks = set->m_pTaskArena;
    }
}

void JobManager::Bind(Job* job, JobSet* set, JobID id) {
    job->task = new (tbb::task::allocate_root(set->m_pCurrentTasks->context())) JobTask(job);
    job->jobSet = set;
    job->id = id;
}

// Linux Civ6 VA 0x3c3fc30
ThreadSchedulerInit::ThreadSchedulerInit(unsigned threads) : task_scheduler_init(threads), observer(threads) { observer.observe(true); }

// Linux Civ6 VA 0x3c3fcfa
ThreadIdObserver::ThreadIdObserver(unsigned threads) : threads(threads), workers(0) { InitializeCurrentThread(0); }

// Linux Civ6 VA 0x3c3fde4
void ThreadIdObserver::on_scheduler_entry(bool worker) {
    if (worker) {
        ASL_OnCreateThread("TBB");
        if (g_ThreadID == 0) InitializeWorkerThread();
    }
}

// Linux Civ6 VA 0x3c3fe7e
void ThreadIdObserver::InitializeWorkerThread() {
    const int id = _InterlockedIncrement(&workers);
    InitializeCurrentThread(id);
    char name[256];
    snprintf(name, sizeof name, "TBB Worker %d", id);
    SetCurrentThreadName(name);
}

// Linux Civ6 VA 0x3c3ff04
tbb::task* JobTask::execute() {
    job->task = nullptr;
    job->jobSet = nullptr;
    job->Execute(g_ThreadID);
    return nullptr;
}

} // namespace Platform
