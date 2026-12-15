#pragma once

#include "GameCore/Map/ComponentIDFixedVector.hpp"

namespace Serialization { class IStream; class OStream; }

namespace Types {

template<class T, int BlockSize, class Allocator, int Alignment>
class BlockAllocator;

// Linux uses 39 cells per 4096-byte block. Free cells hold the next pointer
// in place of the vector. Every grid in one container draws from this pool.
template<>
class BlockAllocator<GameCore::Map::ComponentIDFixedVector, 4096, ::Platform::StaticHeapAllocator<51, 0>, 8> {
    using Cell = GameCore::Map::ComponentIDFixedVector;
    union Slot {
        Slot* next;
        Cell value;
        Slot() : next(nullptr) {}
        ~Slot() {}
    };
    struct Block {
        Slot cells[39];
        Block* previous;
        unsigned char unused[32];
    };
    static_assert(sizeof(Block) == 4096);
    unsigned allocated = 0;
    unsigned blocks = 0;
    Block* head = nullptr;
    Slot* free = nullptr;
    std::allocator<Block> storage;
public:
    BlockAllocator() = default;
    BlockAllocator(const BlockAllocator&) = delete;
    BlockAllocator& operator=(const BlockAllocator&) = delete;
    ~BlockAllocator();
    Cell* Alloc();
    void Free(Cell*);
};

} // namespace Types

namespace GameCore::Map {

using ComponentIDFixedVectorAllocator = ::Types::BlockAllocator<ComponentIDFixedVector, 4096, ::Platform::StaticHeapAllocator<51, 0>, 8>;

class SparseComponentIDGrid {
public:
    SparseComponentIDGrid();
    SparseComponentIDGrid(unsigned width, unsigned height, ComponentIDFixedVectorAllocator*);
    SparseComponentIDGrid(const SparseComponentIDGrid&) = delete;
    SparseComponentIDGrid& operator=(const SparseComponentIDGrid&) = delete;
    ~SparseComponentIDGrid();
    unsigned GetWidth() const;
    unsigned GetHeight() const;
    unsigned GetGridSize() const;
    unsigned GetAllocationCount() const;
    const ComponentIDFixedVector* Get(unsigned index) const;
    const ComponentIDFixedVector* Get(int x, int y) const;
    bool Add(const GameCore::Player::ComponentID&, unsigned index);
    bool Add(const GameCore::Player::ComponentID&, int x, int y);
    ComponentIDFixedVector* Add(int x, int y);
    bool Remove(const GameCore::Player::ComponentID&, int x, int y);
    bool Contains(const GameCore::Player::ComponentID&, int x, int y) const;
    void Clear();
    void Clear(int x, int y);
    void Destroy();
    // XP2 declaration 0x2a4db70
    void Write(Serialization::OStream & stream) const;
    // XP2 declaration 0x2a4de10
    void Read(Serialization::IStream & stream);
private:
    unsigned m_uiWidth = 0;
    unsigned m_uiHeight = 0;
    unsigned m_uiMaxIndex = 0;
    unsigned m_uiNumAllocated = 0;
    ComponentIDFixedVector** m_paEntries = nullptr;
    ComponentIDFixedVectorAllocator* m_pkAllocator = nullptr;
};

static_assert(sizeof(SparseComponentIDGrid) == 32);

} // namespace GameCore::Map
