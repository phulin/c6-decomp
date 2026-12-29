#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.parts/BlockAllocatorEventStreamNodePolicy.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Dispatcher.parts/EventStreamPolicy.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Fallout_Manager_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Eras_EventStream.h"
#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.parts/KeyedBlockContainer.inl"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_EventStream.h"

#include <stdexcept>
#include <utility>
#include <vector>

namespace {
using namespace GameCore::Cache;

void check(bool result, const char* reason) {
    if (!result) throw std::runtime_error(reason);
}

struct Tracked {
    static inline std::vector<int> destroyed;
    int id = -1;
    Tracked() = default;
    Tracked(const Tracked&) = default;
    Tracked(Tracked&& other) : id(std::exchange(other.id, -1)) {}
    ~Tracked() { if (id >= 0) destroyed.push_back(id); }
};
using Node = BlockAllocatorEventStreamNodePolicy<Tracked>;
using Pool = KeyedBlockContainer<Node, 384>;
// XP2 City::EventStream::ms_aEventInstances and its cross-reference table.
static_assert(sizeof(eastl::vector_map<unsigned, Node*>) == 40);
static_assert(sizeof(Pool) == 80);

void nodes() {
    Tracked::destroyed.clear();
    {
        Tracked source;
        source.id = 13;
        Node copied(source);
        copied.data.id = 24;
        check(source.id == 13, "payload alias");
        Node taken(std::move(source));
        check(taken.data.id == 13 && source.id == -1, "payload transfer");
        copied.ALLOC_SetNext(&taken);
        copied.ALLOC_InitializeBlockElement();
        check(copied.ALLOC_GetDeleted() && copied.ALLOC_GetNext() == &taken, "initialize flag only");
        copied.ALLOC_SetDeleted(false);
        Node moved(std::move(copied));
        check(!moved.ALLOC_GetDeleted() && moved.ALLOC_GetNext() == &taken &&
              moved.data.id == 24 && copied.data.id == -1, "node move");
    }
    check(Tracked::destroyed == std::vector<int>{24, 13}, "node ownership");

    using Entry = Map::EventStream::PlotEntry;
    static_assert(sizeof(Entry) == 72);
    Entry plot{};
    plot.m_kCityAttributes.m_eWonderType = 0x2a17;
    const BlockAllocatorEventStreamNodePolicy<Entry> copy(plot);
    plot.m_kCityAttributes.m_eWonderType = 0;
    check(copy.data.m_kCityAttributes.m_eWonderType == 0x2a17, "last field of inline copy");
}

struct TestPool : Pool {
    using Pool::FindAndRemove;
    using Pool::UpdateMaxAllocated;
};

void blocks() {
    Tracked::destroyed.clear();
    {
        TestPool unflushed;
        unflushed[unflushed.Alloc()].data.id = 42;
    }
    check(Tracked::destroyed.empty(), "base allocator releases raw blocks only");
    TestPool pool;
    check(!pool.size() && !pool.capacity() && !pool.max_allocated(), "initial counters");
    check(!pool.FindAndRemove(Pool::INVALID_KEY), "missing key");
    const auto first = pool.Alloc();
    check(first == 0 && pool.entry_size() == 24 && pool.capacity() == 16, "initial block");
    Node* original = &pool[first];
    for (unsigned i = 1; i < 18; ++i) check(pool.Alloc() == i, "key sequence");
    check(pool.capacity() == 32 && &pool[first] == original, "stable block storage");
    check(original->ALLOC_GetNext() == &pool[1] && !original->ALLOC_GetDeleted(),
          "initial free-list order");
    for (int i = 0; i < 18; ++i) pool[i].data.id = i;
    auto* freed = &pool[5];
    pool.Free(5);
    pool.Free(5);
    pool.Free(Pool::INVALID_KEY);
    pool.UpdateMaxAllocated();
    check(!pool.is_element_valid(5) && pool.size() == 17 && pool.max_allocated() == 18, "double free");
    Node incoming;
    incoming.data.id = 55;
    incoming.ALLOC_SetNext(original);
    incoming.ALLOC_SetDeleted(false);
    const auto key = pool.Alloc(std::move(incoming));
    check(key == 18 && &pool[key] == freed && pool[key].data.id == 55 &&
          pool[key].ALLOC_GetNext() == original, "slot reuse and moved metadata");
    pool.max_reserve(0);
    check(pool.size() == 18, "live reserve");
    pool.clear();
    check(Tracked::destroyed == std::vector<int>{5, 17, 16, 15, 14, 13, 12, 11, 10, 9,
                                                 8, 7, 6, 55, 4, 3, 2, 1, 0}, "reverse release");
    check(!pool.capacity() && !pool.size() && !pool.max_allocated() &&
          !pool.is_element_valid(key) && pool.Alloc() == 0, "clear resets keys and peak");
    auto* detached = &pool[0];
    check(pool.FindAndRemove(0) == detached && !pool.is_element_valid(0) && pool.size() == 1,
          "unlink precedes destruction");
    pool.destroy();
    check(!pool.size() && !pool.capacity(), "destroy");
    KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<GameEras::EventStream::Entry>, 74336> eras;
    check(eras.entry_size() == 37168, "two-entry block");
}

void freeAll() {
    Tracked::destroyed.clear();
    using Heap = Platform::StaticHeapAllocator<51, 1005375309>;
    Types::CustomIterableBlockAllocator<Node, 392, Heap, 8> allocator(Heap{});
    Node* first = allocator.Alloc();
    first->data.id = 0;
    Node* second = allocator.Alloc();
    second->data.id = 1;
    for (int i = 2; i < 17; ++i) allocator.Alloc()->data.id = i;
    allocator.Free(second);
    allocator.FreeAll();
    allocator.FreeAll();
    check(Tracked::destroyed == std::vector<int>{1, 16, 15, 14, 13, 12, 11, 10, 9, 8,
                                                 7, 6, 5, 4, 3, 2, 0}, "skip deleted slots");
    check(!allocator.size() && allocator.Capacity() == 32, "retain blocks after FreeAll");
    check(allocator.Alloc() == first && allocator.Alloc() == second,
          "rebuild free links from oldest block");
    allocator.Clear();
    check(!allocator.size() && !allocator.Capacity(), "release retained blocks");
}

void reserve() {
    const auto initial = Dispatcher::GetMaxIdleReserveBytes();
    check(initial == 32768 && !Dispatcher::GetMaxIdleReserveEntries(0), "initial reserve");
    Dispatcher::SetMaxIdleReserveBytes(0);
    check(!Dispatcher::GetMaxIdleReserveEntries(1), "disabled reserve");
    Dispatcher::SetMaxIdleReserveBytes(47);
    check(Dispatcher::GetMaxIdleReserveEntries(24) == 1, "reserve truncation");
    using Entry = Game::Fallout::EventStream::ReactorEntry;
    KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<Entry>, 384> pool;
    const auto a = pool.Alloc(), b = pool.Alloc();
    pool[a].data.m_iPlotID = 37;
    EventStreamPolicy::FreeNode(pool, b);
    check(pool[a].data.m_iPlotID == 37 && pool.size() == 1, "live node");
    EventStreamPolicy::FreeNode(pool, a);
    check(!pool.size() && pool.capacity() == 16 && pool.max_allocated() == 2, "positive reserve");
    Dispatcher::SetMaxIdleReserveBytes(23);
    EventStreamPolicy::FreeNode(pool, a);
    check(pool.capacity() == 16 && pool.Alloc() == 2, "stale ID must skip reserve");
    EventStreamPolicy::FreeNode(pool, 2);
    check(!pool.capacity() && !pool.max_allocated() && pool.Alloc() == 0, "zero reserve");
    Dispatcher::SetMaxIdleReserveBytes(initial);
}
} // namespace

int main() {
    nodes();
    blocks();
    freeAll();
    reserve();
}
