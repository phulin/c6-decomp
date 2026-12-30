#include "CivTech/Libs/Platform/Common/Platform_TempHeap.h"
#include "CivTech/Libs/Platform/Common/Platform_IDebugHelper.h"

#include <algorithm>
#include <cassert>
#include <thread>

// The Windows executable constructs the heap. Give the test host its own
// backing store with the field layout used by both game executables.
namespace Platform {
TempHeap::TempHeap() : m_pMemHead(nullptr), m_uiCurrentOffset(0), m_uiCapacity(0), m_dwFlags(0) {}
TempHeap::~TempHeap() = default;
class IDebugHelper {};
}

namespace {
struct Heap : Platform::TempHeap {
    void attach(byte* storage, size_t size) {
        m_pMemHead = storage;
        m_uiCapacity = size;
    }
    int readers() const { return m_Lock.m_iLock; }
    int offset() const { return m_uiCurrentOffset; }
};
Heap heap;
Platform::IDebugHelper helper;
int heapCalls, debugCalls;
}

extern "C" __declspec(dllexport) Platform::TempHeap* EXP_GetTempHeap() {
    ++heapCalls;
    return &heap;
}
extern "C" __declspec(dllexport) Platform::IDebugHelper* GetDebugHelperForDLL() {
    return ++debugCalls == 1 ? nullptr : &helper;
}

int main() {
    assert(Platform::GetTempHeap() == &heap);
    assert(Platform::GetTempHeap() == &heap && heapCalls == 1);
    assert(!Platform::GetDebugHelper());
    assert(Platform::GetDebugHelper() == &helper);
    assert(Platform::GetDebugHelper() == &helper && debugCalls == 2);

    alignas(16) byte storage[4096];
    assert(!heap.OwnsAllocation(storage));
    heap.attach(storage, sizeof(storage));
    assert(heap.OwnsAllocation(storage) && heap.OwnsAllocation(storage + 4095));
    assert(!heap.OwnsAllocation(storage + 4096));
    void* empty = heap.Allocate(0);
    assert(empty == storage && heap.readers() == 1 && !heap.offset());
    void* first = heap.Allocate(1);
    void* second = heap.Allocate(17);
    assert(first == storage && second == storage + 16);
    assert(!heap.Allocate(4096) && heap.readers() == 3 && heap.offset() == 48);
    heap.DeAllocate(nullptr);
    heap.DeAllocate(first);
    heap.DeAllocate(second);
    assert(heap.readers() == 1 && heap.offset() == 48);
    heap.DeAllocate(empty);
    assert(!heap.readers() && !heap.offset());

    std::thread workers[4];
    byte* blocks[256];
    for (int i = 0; i < 4; ++i) {
        workers[i] = std::thread([&, i] {
            for (int j = i; j < 256; j += 4)
                blocks[j] = static_cast<byte*>(heap.Allocate(16));
        });
    }
    for (auto& worker : workers) worker.join();
    assert(!heap.Allocate(1) && heap.offset() == sizeof(storage));
    std::sort(blocks, blocks + 256);
    for (int i = 0; i < 256; ++i) {
        assert(blocks[i] == storage + 16 * i);
        heap.DeAllocate(blocks[i]);
    }
    assert(!heap.offset() && !heap.readers());
}
