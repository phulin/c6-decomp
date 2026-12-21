#include "Types/LinearAlloc/DefaultInline.inl"
#include "Serialization/FieldStreams.inl"
#include "Types/Vector.inl"
#include "GameCore/Map/SparseComponentIDGrid.hpp"
#include "GameCore/Map/ComponentIDFixedVector.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

// Linux XP2 RVA 0x2a4ef50
uint GameCore::Map::SparseComponentIDGrid::GetGridSize() const {
    return m_uiMaxIndex;
}

// Linux XP2 RVA 0x2a4ef60
uint GameCore::Map::SparseComponentIDGrid::GetAllocationCount() const {
    return m_uiNumAllocated;
}

// Linux XP2 RVA 0x2a4ef70
uint GameCore::Map::SparseComponentIDGrid::GetWidth() const {
    return m_uiWidth;
}

// Linux XP2 RVA 0x2a4ef80
uint GameCore::Map::SparseComponentIDGrid::GetHeight() const {
    return m_uiHeight;
}

namespace GameCore::Map {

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

// Linux XP2 RVA 0x2a4df90
SparseComponentIDGrid::~SparseComponentIDGrid() { Destroy(); }

// Linux XP2 RVA 0x2a4dfa0
void SparseComponentIDGrid::Destroy() {
    if (!m_paEntries) return;
    Clear();
    for (unsigned i = 0; i < m_uiMaxIndex; ++i)
        if (m_paEntries[i]) m_pkAllocator->Free(m_paEntries[i]);
    delete[] m_paEntries;
    m_paEntries = nullptr;
}

// Linux XP2 RVA 0x2a4e010
const GameCore::Map::ComponentIDFixedVector * SparseComponentIDGrid::Get(uint index) const {
    return index < m_uiMaxIndex && m_paEntries ? m_paEntries[index] : nullptr;
}

// Linux XP2 RVA 0x2a4e030
const GameCore::Map::ComponentIDFixedVector * SparseComponentIDGrid::Get(int x, int y) const {
    return Get(y * m_uiWidth + x);
}

// Linux XP2 RVA 0x2a4e040
bool SparseComponentIDGrid::Add(const GameCore::Player::ComponentID & id, uint index) {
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
bool SparseComponentIDGrid::Add(const GameCore::Player::ComponentID & id, int x, int y) {
    return Add(id, y * m_uiWidth + x);
}

// Linux XP2 RVA 0x2a4e0c0
GameCore::Map::ComponentIDFixedVector * SparseComponentIDGrid::Add(int x, int y) {
    const unsigned index = y * m_uiWidth + x;
    if (index >= m_uiMaxIndex || !m_paEntries) return nullptr;
    auto*& cell = m_paEntries[index];
    // The raw-cell overload leaves m_uiNumAllocated unchanged.
    if (!cell) cell = m_pkAllocator->Alloc();
    return cell;
}

// Linux XP2 RVA 0x2a4e100
bool SparseComponentIDGrid::Remove(const GameCore::Player::ComponentID & id, int x, int y) {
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
bool SparseComponentIDGrid::Contains(const GameCore::Player::ComponentID & id, int x, int y) const {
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

} // namespace GameCore::Map

namespace GameCore::Map {

// Linux XP2 RVA 0x2a4df00
SparseComponentIDGrid::SparseComponentIDGrid() = default;

} // namespace GameCore::Map

namespace GameCore::Map {

// Linux XP2 RVA 0x2a4db70
void SparseComponentIDGrid::Write(Serialization::OStream& stream) const {
    stream << 1 << m_uiNumAllocated << m_uiMaxIndex;
    const uint count = m_uiWidth * m_uiHeight;
    auto** entry = m_paEntries;
    for (uint i = 0; i < count; ++i, ++entry) {
        auto* cell = *entry;
        if (!cell) continue;
        stream << i << static_cast<uint>(cell->size());
        for (auto it = cell->begin(); it != cell->end(); ++it) stream << *it;
    }
}

// Linux XP2 RVA 0x2a4de10
void SparseComponentIDGrid::Read(Serialization::IStream& stream) {
    int version;
    stream >> version >> m_uiNumAllocated >> m_uiMaxIndex;
    for (uint i = 0; i < m_uiNumAllocated; ++i) {
        uint index, size;
        stream >> index >> size;
        auto* cell = m_paEntries[index];
        if (!cell) {
            cell = m_pkAllocator->Alloc();
            m_paEntries[index] = cell;
        }
        cell->resize(size);
        for (auto it = cell->begin(); it != cell->end(); ++it) stream >> *it;
    }
}

} // namespace GameCore::Map
