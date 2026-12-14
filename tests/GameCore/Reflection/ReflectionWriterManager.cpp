#include "GameCore/Reflection/ReflectionWriterManager.hpp"

#include <cstddef>
#include <cstdint>
#include <new>
#include <stdexcept>

namespace String {

// Supply bin storage only for the counting heap fixture. XP2 DWARF 0x070a85c6.
struct TrackingHeap {
    inline static unsigned int releases = 0;
    void LocalFree(void* data) {
        ++releases;
        Platform::FreeAligned(data);
    }
};

template<>
class PaletteAllocator<128, TrackingHeap>::Bin {
public:
    Bin* pNext;
    std::uint32_t uiAlignment;
    std::uint32_t uiCurrentOffset;
    unsigned char Mem[128];
};

struct PaletteLifetimeTest {
    static void check(bool valid) {
        if (!valid) throw std::runtime_error("reflection palette lifetime mismatch");
    }

    template<class T>
    static T* create() {
        Platform::StaticHeapAllocator<5, 0> heap;
        return new (heap.LocalAlloc(sizeof(T), alignof(T))) T{};
    }

    using Bins = PaletteAllocator<128, TrackingHeap>;

    static void addBin(Bins& bins) {
        // Release owns the allocation chain. Each bin lives inside its allocation.
        struct Storage {
            Bins::Allocation header;
            Bins::Bin bin;
        };
        static_assert(offsetof(Storage, bin) == 0x10 && sizeof(Bins::Bin) == 0x90);
        auto* storage = create<Storage>();
        storage->header.pNext = bins.m_pAllocs;
        storage->bin = {bins.m_pBins, 16, 4, {'m', 'a', 'p', 0}};
        bins.m_pAllocs = &storage->header;
        bins.m_pBins = &storage->bin;
    }

    static void run() {
        GameCore::Reflection::ReflectionWriterManager manager;
        auto& palette = manager.m_kWriters;
        check(palette.m_Map.empty() && !palette.m_Lock.m_iLock);
        check(!palette.m_Allocator.m_pBins && !palette.m_Allocator.m_pAllocs);

        auto& allocator = palette.m_Map.get_allocator();
        auto copy = allocator;
        check(!copy.mHeadBlock.mpNext && copy.mpFree != allocator.mpFree);
        auto* slot = copy.mpFree;
        for (auto& element : copy.mHeadBlock.maAllocs) {
            check(slot == &element);
            slot = slot->mpNext;
        }
        check(!slot);
        auto* first = copy.mpFree;
        copy.mpFree = first->mpNext;
        copy.deallocate(nullptr, 48);
        check(copy.mpFree == &copy.mHeadBlock.maAllocs[1]);
        copy.deallocate(first, 48);
        check(copy.mpFree == first && first->mpNext == &copy.mHeadBlock.maAllocs[1]);

        TrackingHeap::releases = 0;
        {
            using Blocks = Types::EASTL_LocalBlockAllocator<48, 64, TrackingHeap>;
            Blocks blocks("reflection");
            blocks.mHeadBlock.mpNext = create<Blocks::block>();
            blocks.mHeadBlock.mpNext->mpNext = create<Blocks::block>();
        }
        check(TrackingHeap::releases == 2);
        {
            Bins bins;
            addBin(bins);
            addBin(bins);
            check(bins.m_pBins && bins.m_pBins->pNext);
            bins.Release();
            check(!bins.m_pBins && !bins.m_pAllocs && TrackingHeap::releases == 4);
        }
        check(TrackingHeap::releases == 4);
        {
            Bins bins;
            addBin(bins);
            addBin(bins);
        }
        check(TrackingHeap::releases == 6);
    }
};

} // namespace String

void check_reflection_allocators() {
    Platform::StaticHeapAllocator<5, 0> paletteHeap;
    void* node = paletteHeap.LocalAlloc(48, 16);
    const bool nodeAligned = node && reinterpret_cast<std::uintptr_t>(node) % 16 == 0;
    paletteHeap.LocalFree(node);
    String::PaletteLifetimeTest::check(nodeAligned);

    Platform::HeapAllocator<19, 0> heap;
    Platform::Allocator& base = heap;
    auto* bytes = static_cast<unsigned char*>(base.LocalAlloc(129, 64));
    const bool aligned = bytes && reinterpret_cast<std::uintptr_t>(bytes) % 64 == 0;
    if (aligned) bytes[128] = 42;
    base.LocalFree(bytes);
    String::PaletteLifetimeTest::check(aligned);
    String::PaletteLifetimeTest::run();
}
