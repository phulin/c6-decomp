#include "GameCore/Map/SparseComponentIDGrid.hpp"
#include "Serialization/MessageStream.hpp"
#include "Serialization/Stream.hpp"
#include <ranges>

namespace GameCore::Map {

// Linux XP2 RVA 0x2a4db70
void SparseComponentIDGrid::Write(Serialization::OStream& stream) const {
    using Simulation::MessageStream::Write;
    Write(stream.bytes, 1);
    Write(stream.bytes, m_uiNumAllocated);
    Write(stream.bytes, m_uiMaxIndex);
    for (unsigned i = 0; i < m_uiWidth * m_uiHeight; ++i) {
        const auto* cell = m_paEntries[i];
        if (!cell) continue;
        Write(stream.bytes, i);
        Write(stream.bytes, cell->size());
        for (const auto& id : *cell) Write(stream.bytes, id);
    }
}

// Linux XP2 RVA 0x2a4de10
void SparseComponentIDGrid::Read(Serialization::IStream& stream) {
    using Simulation::MessageStream::Read;
    int version;
    unsigned maximum;
    Read(stream.bytes, version);
    Read(stream.bytes, m_uiNumAllocated);
    Read(stream.bytes, maximum);
    if (maximum != m_uiWidth * m_uiHeight || m_uiNumAllocated > maximum)
        throw std::runtime_error("invalid unit grid extent");
    m_uiMaxIndex = maximum;
    for (unsigned i = 0; i < m_uiNumAllocated; ++i) {
        unsigned index, size;
        Read(stream.bytes, index);
        Read(stream.bytes, size);
        if (index >= maximum || !m_paEntries || !m_pkAllocator)
            throw std::runtime_error("invalid unit cell");
        auto*& cell = m_paEntries[index];
        if (!cell) cell = m_pkAllocator->Alloc();
        cell->resize(size);
        for (auto& id : *cell) Read(stream.bytes, id);
    }
}

// Linux XP2 RVA 0x2a4df00
SparseComponentIDGrid::SparseComponentIDGrid() = default;

// Linux XP2 RVA 0x2a4df10
SparseComponentIDGrid::SparseComponentIDGrid(unsigned width, unsigned height, ComponentIDFixedVectorAllocator* allocator)
    : m_uiWidth(width), m_uiHeight(height), m_uiMaxIndex(width * height),
      m_paEntries(m_uiMaxIndex ? new ComponentIDFixedVector*[m_uiMaxIndex]{} : nullptr), m_pkAllocator(allocator) {}

// Linux XP2 RVA 0x2a4df90
SparseComponentIDGrid::~SparseComponentIDGrid() { Destroy(); }

// Linux XP2 RVA 0x2a4ef70
unsigned SparseComponentIDGrid::GetWidth() const { return m_uiWidth; }

// Linux XP2 RVA 0x2a4ef80
unsigned SparseComponentIDGrid::GetHeight() const { return m_uiHeight; }

// Linux XP2 RVA 0x2a4ef50
unsigned SparseComponentIDGrid::GetGridSize() const { return m_uiMaxIndex; }

// Linux XP2 RVA 0x2a4ef60
unsigned SparseComponentIDGrid::GetAllocationCount() const { return m_uiNumAllocated; }

// Linux XP2 RVA 0x2a4e010
const ComponentIDFixedVector* SparseComponentIDGrid::Get(unsigned index) const {
    return index < m_uiMaxIndex && m_paEntries ? m_paEntries[index] : nullptr;
}

// Linux XP2 RVA 0x2a4e030
const ComponentIDFixedVector* SparseComponentIDGrid::Get(int x, int y) const {
    return Get(y * m_uiWidth + x);
}

// Linux XP2 RVA 0x2a4e040
bool SparseComponentIDGrid::Add(const GameCore::Player::ComponentID& id, unsigned index) {
    if (index >= m_uiMaxIndex || !m_paEntries) return false;
    auto*& cell = m_paEntries[index];
    if (!cell) {
        cell = m_pkAllocator->Alloc();
        ++m_uiNumAllocated;
    }
    if (!cell->Find(id)) cell->push_back(id);
    return true;
}

// Linux XP2 RVA 0x2a4e0b0
bool SparseComponentIDGrid::Add(const GameCore::Player::ComponentID& id, int x, int y) {
    return Add(id, y * m_uiWidth + x);
}

// Linux XP2 RVA 0x2a4e0c0
ComponentIDFixedVector* SparseComponentIDGrid::Add(int x, int y) {
    const unsigned index = y * m_uiWidth + x;
    if (index >= m_uiMaxIndex || !m_paEntries) return nullptr;
    auto*& cell = m_paEntries[index];
    // The raw-cell overload leaves m_uiNumAllocated unchanged.
    if (!cell) cell = m_pkAllocator->Alloc();
    return cell;
}

// Linux XP2 RVA 0x2a4e100
bool SparseComponentIDGrid::Remove(const GameCore::Player::ComponentID& id, int x, int y) {
    const unsigned index = y * m_uiWidth + x;
    if (index >= m_uiMaxIndex || !m_paEntries) return false;
    auto*& cell = m_paEntries[index];
    if (!cell || !cell->Remove(id)) return false;
    if (cell->empty()) {
        m_pkAllocator->Free(cell);
        cell = nullptr;
        --m_uiNumAllocated;
    }
    return true;
}

// Linux XP2 RVA 0x2a4e170
bool SparseComponentIDGrid::Contains(const GameCore::Player::ComponentID& id, int x, int y) const {
    const auto* cell = Get(x, y);
    return cell && cell->Find(id);
}

// Linux XP2 RVA 0x2a4e1a0
void SparseComponentIDGrid::Clear(int x, int y) {
    const unsigned index = y * m_uiWidth + x;
    if (index >= m_uiMaxIndex || !m_paEntries) return;
    auto*& cell = m_paEntries[index];
    if (cell) {
        m_pkAllocator->Free(cell);
        cell = nullptr;
    }
}

// Linux XP2 RVA 0x2a4ddc0
void SparseComponentIDGrid::Clear() {
    if (m_paEntries) {
        for (unsigned i = 0; i < m_uiWidth * m_uiHeight; ++i) {
            if (m_paEntries[i]) m_pkAllocator->Free(m_paEntries[i]);
            m_paEntries[i] = nullptr;
        }
    }
    m_uiNumAllocated = 0;
}

// Linux XP2 RVA 0x2a4dfa0
void SparseComponentIDGrid::Destroy() {
    if (!m_paEntries) return;
    Clear();
    for (unsigned i = 0; i < m_uiMaxIndex; ++i)
        if (m_paEntries[i]) m_pkAllocator->Free(m_paEntries[i]);
    delete[] m_paEntries;
    m_paEntries = nullptr;
}

} // namespace GameCore::Map

namespace Types {

using MapCellPool = GameCore::Map::ComponentIDFixedVectorAllocator;

MapCellPool::~BlockAllocator() {
    while (head) {
        auto* block = head;
        head = block->previous;
        std::destroy_at(block);
        storage.deallocate(block, 1);
    }
}

// Linux XP2 RVA 0x2a4ecc0
GameCore::Map::ComponentIDFixedVector* MapCellPool::Alloc() {
    if (!free) {
        auto* block = std::construct_at(storage.allocate(1));
        ++blocks;
        block->previous = head;
        head = block;
        for (auto& slot : std::views::reverse(block->cells)) {
            slot.next = free;
            free = &slot;
        }
    }
    auto* slot = free;
    free = slot->next;
    ++allocated;
    return std::construct_at(&slot->value);
}

// Linux XP2 RVA 0x2a4ec90
void MapCellPool::Free(Cell* cell) {
    auto* slot = reinterpret_cast<Slot*>(cell);
    std::destroy_at(cell);
    slot->next = free;
    free = slot;
    --allocated;
}

} // namespace Types
