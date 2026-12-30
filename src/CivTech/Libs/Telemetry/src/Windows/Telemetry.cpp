#include "CivTech/Libs/Platform/Windows/Platform_System.h"
#include "CivTech/Libs/Telemetry/src/Telemetry.h"
#include <intrin.h>
#include <cstring>

// The game executable owns the telemetry event system. The queue layout and
// record header come from Windows XP2 0x9947e0 and 0x9946b0.
namespace Telemetry {
namespace {

constexpr unsigned capacity = 0x400000;
constexpr unsigned recordSize = 0x3900;

struct EventHeader {
    unsigned size, type, reserved[2];
};

struct Stream {
    volatile long used;
    unsigned char padding[0x7c];
    unsigned char records[capacity];
};

struct Queue {
    Stream streams[2];
    unsigned int current;
    unsigned char padding[0x7c];
};

struct EventSystem {
    unsigned int state;
    unsigned int active;
    unsigned char padding[0x78];
    Queue queue;
};

static_assert(sizeof(Stream) == 0x400080 && sizeof(Queue) == 0x800180, "XP2 queue stride");
static_assert(sizeof(TagData) == 0x38e8, "XP2 telemetry payload");
static_assert(offsetof(EventSystem, queue) == 0x80, "XP2 event queue");

EventSystem* GetEventSystem() {
    using GetSystem = EventSystem* (*)();
    static std::atomic<EventSystem*> cached{nullptr};
    auto* system = cached.load(std::memory_order_acquire);
    if (!system) {
        auto get = reinterpret_cast<GetSystem>(Platform::GetProcAddress("EXP_GetTelemetryEventSystem"));
        if (get) {
            system = get();
            cached.store(system, std::memory_order_release);
        }
    }
    return system;
}

void Push(Queue& queue, const TagData& data) {
    auto& stream = queue.streams[queue.current & 1];
    long offset;
    do {
        offset = stream.used;
        if (static_cast<unsigned>(offset) > capacity - recordSize) return;
    } while (_InterlockedCompareExchange(&stream.used, offset + recordSize, offset) != offset);
    const EventHeader header = {recordSize, 1, {0, 0}};
    auto* record = stream.records + offset;
    std::memcpy(record, &header, sizeof(header));
    std::memcpy(record + sizeof(header), &data, sizeof(data));
}

} // namespace

void PublishEvent(TagData& data) {
    auto* system = GetEventSystem();
    if (!system) return;
    auto* bytes = reinterpret_cast<unsigned char*>(system);
    auto* lock = reinterpret_cast<volatile long*>(bytes + 0x806200);
    while (_InterlockedCompareExchange(lock, 1, 0) != 0) _mm_pause();
    auto* queue = reinterpret_cast<Queue*>(bytes + offsetof(EventSystem, queue) + sizeof(Queue) * system->active);
    Push(*queue, data);
    _InterlockedExchange(lock, 0);
}

} // namespace Telemetry

namespace Telemetry {

// XP2 0x9947a0 caches the session ID returned by the host, retrying on zero.
static std::atomic<std::uint64_t> sessionHash{0};

std::uint64_t GetSessionHash() {
    const auto hash = sessionHash.load(std::memory_order_relaxed);
    if (hash) return hash;
    auto get = reinterpret_cast<decltype(&GetSessionHash)>(
        Platform::GetProcAddress("EXP_GetTelemetrySessionHash"));
    if (get) {
        const auto value = get();
        sessionHash.store(value, std::memory_order_relaxed);
        return value;
    }
    return sessionHash.load(std::memory_order_relaxed);
}

} // namespace Telemetry

// Other modules can read the current cached value without querying the host.
extern "C" std::uint64_t EXP_GetTelemetrySessionHash() {
    return Telemetry::sessionHash.load(std::memory_order_relaxed);
}
