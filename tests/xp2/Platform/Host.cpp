#include "CivTech/Libs/Platform/Windows/Platform_CriticalSection.h"

#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "CivTech/Libs/Platform/Common/Platform_Log.h"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"
#include "CivTech/Libs/Telemetry/src/Telemetry.h"
#include <cassert>

namespace Telemetry {
std::uint64_t GetSessionHash();
void PublishEvent(TagData&);
}

namespace {
using namespace Platform;
alignas(128) unsigned char telemetry[0x806280];
unsigned int calls, hashes, logged;
JobSet* expected;
constexpr JobListHandle handle = 0x123456789abcdef0ull;

void record(const wchar_t* channel, const char* message, unsigned length) {
    assert(std::wcscmp(channel, L"channel") == 0);
    assert(length == 3 && std::memcmp(message, "abc", length) == 0);
    ++logged;
}
}

extern "C" {
__declspec(dllexport) void* EXP_GetTelemetryEventSystem() { return telemetry; }
__declspec(dllexport) void EXP_GetLoggingOptions(std::uint64_t& enabled, std::uint64_t& options) {
    enabled = 9;
    options = 34;
}
__declspec(dllexport) decltype(&record) EXP_GetLogEventCallback() { return record; }

// The EXE and GameCore both export the same name. Route host lookups
// to the fake EXE provider while directly testing the GameCore getter.
#pragma comment(linker, "/export:EXP_GetTelemetrySessionHash=HostSessionHash")
std::uint64_t EXP_GetTelemetrySessionHash();

std::uint64_t HostSessionHash() {
    ++hashes;
    return hashes == 1 ? 0 : handle;
}

__declspec(dllexport) JobListHandle EXP_JobManager_CreateJobList() {
    assert(calls++ == 0);
    return handle;
}
__declspec(dllexport) void EXP_JobManager_PushJobOntoList(JobListHandle list, Job* job,
                                                          JobSet* set, JobID id) {
    assert(calls++ == 1 && list == handle && !job && set == expected);
    assert(std::strcmp(id.m_szName, "test") == 0 && id.m_nChannel == 22);
}
__declspec(dllexport) void EXP_JobManager_SpawnList(JobListHandle list) {
    assert(calls++ == 2 && list == handle);
}
__declspec(dllexport) void EXP_JobManager_Wait(JobSet* set, JobID id) {
    assert(calls++ == 3 && set == expected && id.m_nChannel == 30);
}
__declspec(dllexport) void EXP_JobManager_FreeJobList(JobListHandle list) {
    assert(calls++ == 4 && list == handle);
}
__declspec(dllexport) void EXP_JobManager_DestroyJobSet(JobSet* set) {
    assert(calls++ == 5 && set == expected);
}
}

int main() {
    Telemetry::TagData data(2);
    data.SetTelemetryEventName("TestEvent");
    Telemetry::PublishEvent(data);
    auto* record = telemetry + 0x100;
    assert(*reinterpret_cast<unsigned*>(telemetry + 0x80) == 0x3900);
    assert(*reinterpret_cast<unsigned*>(record) == 0x3900);
    assert(*reinterpret_cast<unsigned*>(record + 4) == 1);
    assert(std::memcmp(record + 16, &data, sizeof(data)) == 0);
    assert(*reinterpret_cast<unsigned*>(telemetry + 0x806200) == 0);
    // Switch to the other stream, then simulate a full buffer.
    *reinterpret_cast<unsigned*>(telemetry + 0x800180) = 1;
    Telemetry::PublishEvent(data);
    auto& size = *reinterpret_cast<unsigned*>(telemetry + 0x400100);
    assert(size == 0x3900);
    size = 0x3ffff0;
    Telemetry::PublishEvent(data);
    assert(size == 0x3ffff0 && !telemetry[0x806200]);

    CriticalSection lock;
    lock.Enter();
    assert(lock.Try());
    lock.Leave();
    lock.Leave();
    for (int pass = 0; pass < 2; ++pass) {
        calls = 0;
        std::uint64_t enabled = 0, options = 0;
        GetLoggingOptions(enabled, options);
        assert(enabled == 9 && options == 34);
        LogEvent(L"channel", "abc", 3);
        JobManager::DestroyJobSet(nullptr);
        {
            JobSet set;
            expected = &set;
            auto list = JobManager::CreateJobList();
            JobManager::PushJobOntoList(list, nullptr, &set, JobID("test", 22));
            JobManager::SpawnList(list);
            set.Wait("wait", 30);
            JobManager::FreeJobList(list);
        }
        assert(calls == 6);
    }
    assert(logged == 2);
    assert(EXP_GetTelemetrySessionHash() == 0 && hashes == 0);
    assert(Telemetry::GetSessionHash() == 0);
    assert(EXP_GetTelemetrySessionHash() == 0 && hashes == 1);
    assert(Telemetry::GetSessionHash() == handle);
    assert(Telemetry::GetSessionHash() == handle && hashes == 2);
    assert(EXP_GetTelemetrySessionHash() == handle && hashes == 2);
}
